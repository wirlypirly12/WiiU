#pragma once
#include "../mem/mem.h"
#include "../util/util.hpp"
#include <thread>
#include <functional>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

namespace RBX {

    class Instance {
    protected:
        uintptr_t address = 0;
        uintptr_t ptr = 0;
        mem* memory = nullptr;

    private:
        std::function<void(Instance)> childAddedCallback;
        std::function<void(Instance)> childRemovedCallback;

         
         
        static std::string readAsciiString(mem* memory, uintptr_t rawAddr, bool allowRetry = true) {
            if (!memory || rawAddr == 0 || rawAddr < 0x10000 || rawAddr > 0x7FFFFFFFFFFF)
                return {};

            std::string result;
            result.reserve(64);

            for (int i = 0; i < 64; ++i) {
                char c = memory->read<char>(rawAddr + i);
                if (c == '\0') break;
                if (c < 0x20 || c > 0x7E) { result.clear(); break; }
                result.push_back(c);
            }

             
            if (result.empty() && allowRetry) {
                uintptr_t chased = memory->read<uintptr_t>(rawAddr);
                return readAsciiString(memory, chased, false);
            }

            return result;
        }

    public:
        std::string name;
        std::string className;
        bool isNil = true;

        Instance() = default;

        Instance(uintptr_t address, mem* memory, bool addressIsPointer = false) {
            if (!memory || address == 0) return;

            this->memory = memory;

            if (addressIsPointer) {
                this->ptr = address;
                address = memory->read<uintptr_t>(address);
                if (address == 0) return;
            }

            this->address = address;

             
            uintptr_t nameContainer = memory->read<uintptr_t>(address + Offsets::Instance::NameContainer);
            if (nameContainer == 0 || nameContainer < 0x10000 || nameContainer > 0x7FFFFFFFFFFF)
                return;

            name = readAsciiString(memory, nameContainer + Offsets::Instance::Name);
            if (name.empty()) return;

             
            uintptr_t classDesc = memory->read<uintptr_t>(address + Offsets::Instance::ClassDescriptor);
            uintptr_t classNameRaw = classDesc + Offsets::Instance::ClassName;

            className = readAsciiString(memory, classNameRaw);
            if (className.empty()) return;

            isNil = false;
        }

         
        template<typename T>
        T as() const { return T(address, memory); }

        bool operator==(const Instance& other) const {
            return address == other.address;
        }

        uintptr_t operator+(uintptr_t offset) const {
            return address + offset;
        }

        uintptr_t getInstance() const { return address; }
        uintptr_t getPtr()      const { return ptr; }

         
        std::vector<Instance> getChildren(size_t maxChildren = 1000) const {
            std::vector<Instance> children;
            if (!memory || address == 0) return children;

            uintptr_t start = memory->read<uintptr_t>(address + Offsets::Instance::ChildrenStart);
            uintptr_t dataBegin = memory->read<uintptr_t>(start);
            uintptr_t end = memory->read<uintptr_t>(start + Offsets::Instance::ChildrenEnd);

            if (end <= dataBegin) return children;

            size_t childCount = (end - dataBegin) / sizeof(uintptr_t);
            if (childCount > maxChildren) return children;

            children.reserve(childCount);
            for (uintptr_t i = dataBegin; i < end; i += sizeof(uintptr_t)) {
                Instance c(i, memory,  true);
                if (!c.isNil)
                    children.push_back(std::move(c));
            }

            return children;
        }

        std::vector<Instance> get_children(size_t max_children = 1000) const
        {
            return getChildren(max_children);
        }

        Instance findFirstChild(std::string_view childName) const {
            for (auto& c : getChildren())
                if (c.name == childName) return c;
            return {};
        }

        Instance find_first_child(std::string_view childName) const
        {
            return findFirstChild(childName);
        }

        Instance findFirstChildOfClass(std::string_view childClass) const {
            for (auto& c : getChildren())
                if (c.className == childClass) return c;
            return {};
        }

        Instance getParent() const {
            if (!memory || address == 0) return {};
            uintptr_t parent = memory->read<uintptr_t>(address + Offsets::Instance::Parent);
            return Instance(parent, memory);
        }

         
        void onChildAdded(std::function<void(Instance)> cb) { childAddedCallback = std::move(cb); }
        void onChildRemoved(std::function<void(Instance)> cb) { childRemovedCallback = std::move(cb); }

         
         
        void listenForChildren() {
            std::thread([
                memory = this->memory,
                addr = this->address,
                addedCb = this->childAddedCallback,
                removedCb = this->childRemovedCallback
            ]() {
                    std::vector<uintptr_t> seen;
                    seen.reserve(64);

                    while (true) {
                        if (!memory) {
                            std::this_thread::sleep_for(std::chrono::seconds(1));
                            continue;
                        }

                        uintptr_t start = memory->read<uintptr_t>(addr + Offsets::Instance::ChildrenStart);
                        uintptr_t dataBegin = memory->read<uintptr_t>(start);
                        uintptr_t end = memory->read<uintptr_t>(start + Offsets::Instance::ChildrenEnd);

                        std::vector<uintptr_t> current;
                        if (end > dataBegin) {
                            size_t count = (end - dataBegin) / sizeof(uintptr_t);
                            if (count <= 10000) {
                                current.reserve(count);
                                for (uintptr_t i = dataBegin; i < end; i += sizeof(uintptr_t)) {
                                    uintptr_t childAddr = memory->read<uintptr_t>(i);
                                    if (!childAddr) continue;
                                    current.push_back(childAddr);

                                     
                                    if (addedCb &&
                                        std::find(seen.cbegin(), seen.cend(), childAddr) == seen.cend()) {
                                        Instance c(childAddr, memory);
                                        if (!c.isNil) addedCb(std::move(c));
                                    }
                                }
                            }
                        }

                         
                        if (removedCb) {
                            for (uintptr_t old : seen) {
                                if (std::find(current.cbegin(), current.cend(), old) == current.cend())
                                    removedCb(Instance(old, memory));
                            }
                        }

                        seen = std::move(current);
                        std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    }
                }).detach();
        }
    };

}  