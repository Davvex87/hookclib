#include <stdio.h>
#include <hookclib.h>

HookTrampoline* staticTramp;

int GetNum()
{
	return 10;
}

int HookNum()
{
	return 5;
}

int main(void)
{
	printf("Number before hook: %i\n", GetNum());
	HookTrampoline* tramp = hookclib_createHook((void*)GetNum, (void*)HookNum);
	staticTramp = tramp;
	hookclib_enableHook(tramp);
	printf("Number after enable hook: %i\n", GetNum());
	hookclib_disableHook(tramp);
	printf("Number after disable hook: %i\n", GetNum());
	hookclib_removeHook(tramp);
	return 0;
}
