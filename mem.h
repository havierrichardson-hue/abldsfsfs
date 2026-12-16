#pragma once
#include <cstdint>
#include <vector>
namespace mem {
    template <typename T>
    T read(uintptr_t addr) { return *reinterpret_cast<T*>(addr); }
    template <typename T>
    void write(uintptr_t addr, T any) {
		DWORD old;
		VirtualProtect(reinterpret_cast<void*>(addr), sizeof(any), PAGE_EXECUTE_READWRITE, &old);
		*reinterpret_cast<T*>(addr) = any;
		VirtualProtect(reinterpret_cast<void*>(addr), sizeof(any), old, &old);
	}
	bool valid(uintptr_t addr) { return addr > 0 && addr < 0x00007FFFFFFFFFFF; }
	uintptr_t sigscan(const char* namemodule, const char* pattern)
	{
		__int64 moduleAdressmm = 0;
		moduleAdressmm = (__int64)GetModuleHandleA(namemodule);

		static auto patternToByteZmm = [](const char* pattern)
			{
				auto       bytesmm = std::vector<int>{};
				const auto startmm = const_cast<char*>(pattern);
				const auto endmm = const_cast<char*>(pattern) + strlen(pattern);

				for (auto currentmm = startmm; currentmm < endmm; ++currentmm)
				{
					if (*currentmm == '?')
					{
						++currentmm;
						if (*currentmm == '?')
							++currentmm;
						bytesmm.push_back(-1);
					}
					else { bytesmm.push_back(strtoul(currentmm, &currentmm, 16)); }
				}
				return bytesmm;
			};

		const auto dosHeadermm = (PIMAGE_DOS_HEADER)moduleAdressmm;
		const auto ntHeadersmm = (PIMAGE_NT_HEADERS)((std::uint8_t*)moduleAdressmm + dosHeadermm->e_lfanew);

		const auto sizeOfImage = ntHeadersmm->OptionalHeader.SizeOfImage;
		auto       patternBytesmm = patternToByteZmm(pattern);
		const auto scanBytesmm = reinterpret_cast<std::uint8_t*>(moduleAdressmm);

		const auto smm = patternBytesmm.size();
		const auto dmm = patternBytesmm.data();

		for (auto imm = 0ul; imm < sizeOfImage - smm; ++imm)
		{
			bool foundmm = true;
			for (auto jmm = 0ul; jmm < smm; ++jmm)
			{
				if (scanBytesmm[imm + jmm] != dmm[jmm] && dmm[jmm] != -1)
				{
					foundmm = false;
					break;
				}
			}
			if (foundmm) { return reinterpret_cast<uintptr_t>(&scanBytesmm[imm]); }
		}
		assert(false && "Failed to find some signature.");
		return NULL;
	}
	template <typename T = void*>
	inline T GetVFunc(const void* thisptr, std::size_t nIndex)
	{
		return (*static_cast<T* const*>(thisptr))[nIndex];
	}

	template <typename T, std::size_t nIndex, class CBaseClass, typename... Args_t>
	static inline T CallVFunc(CBaseClass* thisptr, Args_t... argList)
	{
		using VirtualFn_t = T(__thiscall*)(const void*, decltype(argList)...);
		return (*reinterpret_cast<VirtualFn_t* const*>(reinterpret_cast<std::uintptr_t>(thisptr)))[nIndex](thisptr, argList...);
	}

	template<typename T = void*>
	inline T CallVFunc(void* class_ptr, int index)
	{
		void** __vfptr = *reinterpret_cast<void***>(class_ptr);
		return reinterpret_cast<T>(__vfptr[index]);
	}
	template <typename T = uintptr_t>
	T GetAbsoluteAddress(T relative_address, int pre_offset = 0x0, int post_offset = 0x0)
	{
		relative_address += pre_offset;
		relative_address += sizeof(std::int32_t) + *reinterpret_cast<std::int32_t*>(relative_address);
		relative_address += post_offset;
		return relative_address;
	}
	inline uintptr_t ResolveRelativeAddress(uintptr_t address, std::uint32_t rva_offset, std::uint32_t rip_offset)
	{
		std::uint32_t rva = *reinterpret_cast<std::uint32_t*>(address + rva_offset);
		std::uint64_t rip = reinterpret_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(address)) + rip_offset;

		return reinterpret_cast<uintptr_t>(reinterpret_cast<std::uint8_t*>(rva + rip));
	}
}