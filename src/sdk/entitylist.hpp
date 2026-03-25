#pragma once
#include <cstdint>
#include "offsets.hpp"
#include "entity.hpp"
#include "../util/module_memory_access.hpp"

class CEntityList {
public:
    uintptr_t base;

    CEntityList(uintptr_t addr = 0) : base(addr) {}

    bool IsValid() const {
        return base > 0x100000 && base < 0x7FFFFFFEFFFF;
    }

    uintptr_t GetIdentity(int index) const {
        if (!IsValid() || index < 0)
            return 0;

        uintptr_t list_entry = 0;
        int chunk = (index & 0x7FFF) >> 9;
        if (!mem_access::safe_read_entity(base + 0x10 + (8ULL * chunk), list_entry))
            return 0;
        if (!list_entry)
            return 0;
        uintptr_t identity = 0;
        if (!mem_access::safe_read_entity(list_entry + 0x10ULL * (index & 0x1FF), identity))
            return 0;
        return identity;
    }

    uintptr_t GetPawnFromHandle(uint32_t handle) const {
        if (!IsValid() || handle == 0)
            return 0;
        int index = handle & 0x7FFF;
        uintptr_t identity = GetIdentity(index);
        if (!identity)
            return 0;
        uintptr_t pawn = 0;
        if (!mem_access::safe_read_entity(identity + 0x8, pawn))
            return 0;
        return pawn;
    }

    uintptr_t GetPawnFromIndex(int index) const {
        if (!IsValid() || index <= 0)
            return 0;
        uintptr_t identity = GetIdentity(index);
        if (!identity)
            return 0;
        uintptr_t pawn = 0;
        mem_access::safe_read_entity(identity + 0x8, pawn);
        return pawn;
    }
};
