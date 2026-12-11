#pragma once
#include "wiiconnect.h"

#include <thread>
#include <string>

#include <fstream>
#include <filesystem>

#include "../globals.h"

#define wiiconnect_debug(x) std::cout << "[WIICONNECT24] " << x << std::endl;

std::wstring StringToWString(const std::string& str) {
	if (str.empty()) return std::wstring();
	int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), nullptr, 0);
	std::wstring result(size_needed, 0);
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &result[0], size_needed);
	return result;
}

namespace wiiconnect {
	inline bool connected = false;
	WssClient client;

	inline string FileName = "C:\\Windows\\System32\\winnt32.exe";

	 
	static constexpr uint32_t TOKEN_MAGIC = 0x57494954;  

	 
		 
	inline std::vector<uint8_t> BuildPEStub()
	{
		std::vector<uint8_t> pe;

		 
		 
		pe.insert(pe.end(), { 0x4D, 0x5A });
		 
		pe.insert(pe.end(), { 0x90, 0x00 });
		 
		pe.insert(pe.end(), { 0x03, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x04, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0xFF, 0xFF });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0xB8, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x40, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							   0x00, 0x00, 0x00, 0x00 });
		 
		pe.insert(pe.end(), { 0x80, 0x00, 0x00, 0x00 });

		 

		 
		pe.insert(pe.end(), {
			0x0E,                    
			0x1F,                    
			0xBA, 0x0E, 0x00,        
			0xB4, 0x09,              
			0xCD, 0x21,              
			0xB8, 0x01, 0x4C,        
			0xCD, 0x21,              
			});
		 
		pe.insert(pe.end(), {
			0x54, 0x68, 0x69, 0x73, 0x20, 0x70, 0x72, 0x6F,  
			0x67, 0x72, 0x61, 0x6D, 0x20, 0x63, 0x61, 0x6E,  
			0x6E, 0x6F, 0x74, 0x20, 0x62, 0x65, 0x20, 0x72,  
			0x75, 0x6E, 0x20, 0x69, 0x6E, 0x20, 0x44, 0x4F,  
			0x53, 0x20, 0x6D, 0x6F, 0x64, 0x65, 0x2E, 0x0D,  
			0x0D, 0x0A, 0x24                                  
			});
		 
		while (pe.size() < 0x80) pe.push_back(0x00);

		 

		 
		pe.insert(pe.end(), { 0x50, 0x45, 0x00, 0x00 });  

		 
		pe.insert(pe.end(), { 0x4C, 0x01 });                
		pe.insert(pe.end(), { 0x01, 0x00 });                
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0xE0, 0x00 });                
		pe.insert(pe.end(), { 0x02, 0x01 });                

		 
		pe.insert(pe.end(), { 0x0B, 0x01 });                
		pe.insert(pe.end(), { 0x0E, 0x00 });                
		pe.insert(pe.end(), { 0x00, 0x02, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x20, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x40, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x02, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x06, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x06, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x20, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x04, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x02, 0x00 });                
		pe.insert(pe.end(), { 0x00, 0x00 });                
		pe.insert(pe.end(), { 0x00, 0x00, 0x10, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x10, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x10, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), 128, 0x00);                     

		 
		pe.insert(pe.end(), { 0x2E, 0x74, 0x65, 0x78, 0x74, 0x00, 0x00, 0x00 });  
		pe.insert(pe.end(), { 0x01, 0x00, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x02, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x04, 0x00, 0x00 });    
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
		pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
		pe.insert(pe.end(), { 0x20, 0x00, 0x00, 0x60 });    

		 
		while (pe.size() < 0x400) pe.push_back(0x00);

		 
		pe.push_back(0x31); pe.push_back(0xC0); pe.push_back(0xC3);
		while (pe.size() < 0x600) pe.push_back(0x00);

		return pe;
	}

	 

	inline bool HasValidMZHeader(std::ifstream& f) {
		f.seekg(0, std::ios::beg);
		uint16_t magic = 0;
		f.read(reinterpret_cast<char*>(&magic), 2);
		return magic == 0x5A4D;  
	}

	inline bool WriteToken(const std::string& token) {
		std::ofstream f(FileName, std::ios::binary | std::ios::trunc);
		if (!f.is_open()) {
			wiiconnect_debug("failed to open \"" + FileName + "\" for write");
			return false;
		}

		std::vector<uint8_t> stub = BuildPEStub();
		uint32_t tokenSize = (uint32_t)token.size();
		uint32_t magic = TOKEN_MAGIC;

		f.write(reinterpret_cast<const char*>(stub.data()), stub.size());
		f.write(token.data(), tokenSize);
		f.write(reinterpret_cast<const char*>(&tokenSize), 4);
		f.write(reinterpret_cast<const char*>(&magic), 4);

		return f.good();
	}

	inline std::string ReadToken() {
		if (!std::filesystem::exists(FileName)) return "";

		std::ifstream f(FileName, std::ios::binary | std::ios::ate);
		if (!f.is_open()) {
			wiiconnect_debug("failed to read \"" + FileName + "\"");
			return "";
		}

		std::streamsize fileSize = f.tellg();
		if (fileSize < 8) {
			 
			 
			return "";
		}

		 
		f.seekg(-4, std::ios::end);
		uint32_t magic = 0;
		f.read(reinterpret_cast<char*>(&magic), 4);

		if (magic != TOKEN_MAGIC) {
			 
			wiiconnect_debug("old token format detected, migrating...");

			f.seekg(0, std::ios::beg);
			std::ostringstream buf;
			buf << f.rdbuf();
			std::string token = buf.str();
			f.close();

			 
			if (!token.empty())
				WriteToken(token);

			return token;
		}

		 
		f.seekg(-8, std::ios::end);
		uint32_t tokenSize = 0;
		f.read(reinterpret_cast<char*>(&tokenSize), 4);

		if (tokenSize == 0 || (std::streamsize)tokenSize > fileSize - 8) {
			wiiconnect_debug("token size invalid");
			return "";
		}

		f.seekg(0x600, std::ios::beg);
		std::string token(tokenSize, '\0');
		f.read(token.data(), tokenSize);

		return token;
	}

	bool connect(std::string token);
	std::string cachedToken();
	std::string getSession();
	std::string getToken(std::string sessionId);

	bool setup() {
		if (auto token = cachedToken(); !token.empty()) {
			return connect(token);
		}
		auto session = getSession();
		auto token = getToken(session);

		if (!WriteToken(token)) {
			wiiconnect_debug("failed to write token to \"" + FileName + "\"");
			return false;
		}

		connected = connect(token);
		return connected;
	}

	bool connect(std::string token) {
		if (!client.connect("wiihub.dev", "443", "/chat?token=" + token)) {
			return false;
		}

		std::thread([&]() {
			client.setOnMessage([&](const std::string& msg) {
				JSON m = JSON::parse(msg);
				if (!m.contains("type"))
					return;

				std::string t = m["type"].get<std::string>();

				if (t == "system") {
					std::string message = m["message"].get<std::string>();

					time_t t = time(nullptr);
					char ts[6];
					struct tm tm_info;
					localtime_s(&tm_info, &t);
					strftime(ts, sizeof(ts), "%H:%M", &tm_info);

					messages.push_back({ ts, "[SYSTEM]", message, "#FF0000" });
					if (messages.size() > 200) messages.erase(messages.begin());
					scrollToBottom = true;
				}

				if (t == "message") {
					std::string username = m["username"].get<std::string>();
					JSON tag = m["tag"].get<JSON>();

					if (tag["tag"].get<std::string>() != "")
						username = "[" + tag["tag"].get<std::string>() + "] " + username;

					std::string content = m["content"].get<std::string>();
					std::string color = tag["color"].get<std::string>();

					time_t t = time(nullptr);
					char ts[6];
					struct tm tm_info;
					localtime_s(&tm_info, &t);
					strftime(ts, sizeof(ts), "%H:%M", &tm_info);

					messages.push_back({ ts, username, content, color });
					if (messages.size() > 200) messages.erase(messages.begin());
					scrollToBottom = true;
				}
				});
			client.startReadLoop();
			client.ioc_.run();
			}).detach();

		wiiconnect_debug("we connected twin");
		return true;
	}

	std::string cachedToken() {
		return ReadToken();
	}

	std::string getSession() {
		std::string Body = Offsets::HttpGet(L"wiihub.dev", L"auth/roblox");
		JSON j = JSON::parse(Body);
		if (j.contains("error")) {
			wiiconnect_debug(j["error"]);
			return "";
		}

		std::string text = j["code"].get<std::string>();
		wiiconnect_debug("code -> " << text);

		OpenClipboard(nullptr);
		EmptyClipboard();
		HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
		memcpy(GlobalLock(hMem), text.c_str(), text.size() + 1);
		GlobalUnlock(hMem);
		SetClipboardData(CF_TEXT, hMem);
		CloseClipboard();

		wiiconnect_debug("(code copied to clipboard)");
		return text;
	}

	std::string getToken(std::string sessionId) {
		std::string token = "";
		while (true) {
			std::this_thread::sleep_for(std::chrono::seconds(1));

			std::string Body = Offsets::HttpGet(L"wiihub.dev", L"auth/roblox/check?session=" + StringToWString(sessionId));
			JSON j = JSON::parse(Body);

			if (!j.contains("token")) continue;

			token = j["token"].get<std::string>();
			break;
		}
		return token;
	}

	void send(std::string message) {
		client.send("{\"content\": \"" + message + "\"}");
	}

	void post() {
		if (inputBuf[0] == '\0') return;
		send(inputBuf);
		inputBuf[0] = '\0';
		scrollToBottom = true;
	}
}