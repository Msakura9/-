#include <REGX52.H>
#include <intrins.h>
void DelayUs(unsigned int t) 
	{
    while(t--) {
        _nop_();
    }
}