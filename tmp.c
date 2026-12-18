#include <stdint.h>
#include <stdio.h>

uint32_t V = 0;

uint32_t HAL_GetTick(void) { return V; }
#define Q 1
int main(void)
{
	static uint32_t pr = 0, diff_ms;
	pr = HAL_GetTick();
	printf("%ld (%d)\n", diff_ms, pr);

	for(uint64_t i = 0; i < 0x1FFFFFFFF + 1048768*0; i++)
	{
		diff_ms = (HAL_GetTick() - pr);
		if(diff_ms > 0x7FFFFFFF) diff_ms = 0xFFFFFFFF - pr + HAL_GetTick();
		pr = HAL_GetTick();
		V += Q;
		if(diff_ms != Q) printf("not 1! %lld @ %lld\n", diff_ms, i);
		if((i % 0xF000000) == 0) printf("x%llx\n", i);
	}
	return 0;
}