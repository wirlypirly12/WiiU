#include "mem.h"

DWORD mem::getProcId(const wchar_t* procName) {
	DWORD pid = NULL;

	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE) {
		return pid;
	}

	PROCESSENTRY32 pe = { .dwSize = sizeof(PROCESSENTRY32) };

	if (!Process32First(snap, &pe))
		return pid;

	do {
		if (wcscmp(pe.szExeFile, procName) == 0) {
			pid = pe.th32ProcessID;
			break;
		}
	} while (Process32Next(snap, &pe));

	CloseHandle(snap);

	return pid;
}

bool mem::initialized() const {
	if (!this->pid || !this->handle)
		return false;

	DWORD exitCode = 0;
	if (!GetExitCodeProcess(this->handle, &exitCode))
		return false;

	return exitCode == STILL_ACTIVE;
}

bool mem::isFocused() const {
	HWND focusedWin = GetForegroundWindow();
	if (!focusedWin)
		return false;

	DWORD pid = 0;

	GetWindowThreadProcessId(
		GetForegroundWindow(),
		&pid
	);
	return this->pid == pid;
}

bool mem::attach() {
	this->pid = getProcId(L"RobloxPlayerBeta.exe");
	if (!this->pid)
		return false;

	this->handle = OpenProcess(PROCESS_ALL_ACCESS, 0, this->pid);
	if (!this->handle)
		return false;

	this->rblxHWND = FindWindowA(nullptr, "Roblox");

	return true;
}

mem::mem() {
	
	attach();

	HMODULE ntdll = GetModuleHandleA("ntdll.dll");
	ReadVirtualMemory = reinterpret_cast<pNtReadVirtualMemory>(GetProcAddress(ntdll, "NtReadVirtualMemory"));
	WriteVirtualMemory = reinterpret_cast<pNtWriteVirtualMemory>(GetProcAddress(ntdll, "NtWriteVirtualMemory"));
}

mem::~mem() {
	if (this->handle) {
		CloseHandle(this->handle);
	}
	this->pid = NULL;
}

uintptr_t mem::getModuleAddress(const wchar_t* modName)
{
	uintptr_t address = 0;

	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, this->pid);
	if (snap == INVALID_HANDLE_VALUE)
		return address;

	MODULEENTRY32 me = { .dwSize = sizeof(MODULEENTRY32) };


	if (!Module32First(snap, &me))
		return 0;

	do {
		if (wcscmp(me.szModule, modName) == 0) {
			address = (uintptr_t)me.modBaseAddr;
			break;
		}
	} while (Module32Next(snap, &me));

	CloseHandle(snap);

	return address;
}

HWND mem::getRobloxHWND() const {
	return this->rblxHWND;
}

