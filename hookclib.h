/*
MIT License

Copyright (c) 2025 Davvex87

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef _HOOKCLIB_
#define _HOOKCLIB_

#ifdef __cplusplus
extern "C" {
#else
#define nullptr NULL
#endif

#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include "archm.h"

typedef struct _HookTrampoline
{
	void* originalFunc;
	void* targetFunc;
	uint8_t originalBytes[5];
} HookTrampoline;


uint8_t jmpInstr[5] = {0xe9, 0x0, 0x0, 0x0, 0x0}; // jump instruction for i386

static size_t _getPageSize()
{
	static size_t pageSize = 0;
	if (pageSize == 0)
	{
		SYSTEM_INFO si;
		GetSystemInfo(&si);
		pageSize = si.dwPageSize;
	}
	return pageSize;
}

void _writeJumpRel(void* pos, void* dest)
{
	uint32_t relAddr = (uint32_t)dest - ((uint32_t)pos + sizeof(jmpInstr));
	memcpy(jmpInstr + 1, &relAddr, 4);
	memcpy(pos, jmpInstr, sizeof(jmpInstr));
}

HookTrampoline* hookclib_createHook(void* origFunc, void* overFunc)
{
	HookTrampoline* info = (HookTrampoline*)malloc(sizeof(HookTrampoline));
	info->originalFunc = origFunc;
	info->targetFunc = overFunc;
	memset(info->originalBytes, 0, sizeof(info->originalBytes));
	return info;
}

void hookclib_enableHook(HookTrampoline* tramp)
{
	DWORD oldProtect;
	VirtualProtect(tramp->originalFunc, _getPageSize(), PAGE_EXECUTE_READWRITE, &oldProtect);

	memcpy(tramp->originalBytes, tramp->originalFunc, sizeof(tramp->originalBytes));

	_writeJumpRel(tramp->originalFunc, tramp->targetFunc);

	VirtualProtect(tramp->originalFunc, _getPageSize(), oldProtect, &oldProtect);
}

void hookclib_disableHook(HookTrampoline* tramp)
{
	DWORD oldProtect;
	VirtualProtect(tramp->originalFunc, _getPageSize(), PAGE_EXECUTE_READWRITE, &oldProtect);

	memcpy(tramp->originalFunc, tramp->originalBytes, sizeof(tramp->originalBytes));

	VirtualProtect(tramp->originalFunc, _getPageSize(), oldProtect, &oldProtect);
}

void hookclib_removeHook(HookTrampoline* tramp)
{
	free(tramp);
}

#ifdef __cplusplus
}
#endif
#endif
