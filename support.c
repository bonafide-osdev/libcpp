/*
 * this is taken from http://www.invalidsoftware.net/os/?the_id=11
 * Note - The list is not sorted into order of precedence, in a complex 
 * hierarchy the constructors could be called in an incorrect order!
 */

#include "os.h"

// Called from startcpp.s around main()
void _main(void);
void _atexit(void);

void _main(void)
{
	//Walk and call the constructors in the ctor_list
	
	//the ctor list is defined in the linker script
	extern void (*_CTOR_LIST__)(void);
	
	//hold current constructor in list
	void (**constructor)(void) = &_CTOR_LIST__;
	
	//the first int is the number of constructors
	int total = *(int *)constructor;
	
	//increment to first constructor
	constructor++;
	
	while(total) {
		(*constructor)();
		total--;
		constructor++;
	}
}

void _atexit(void)
{
	if (thread_count() != 1) return;

	//Walk and call the deconstructors in the dtor_list
	
	//the dtor list is defined in the linker script
	extern void (*_DTOR_LIST__)(void) ;
	
	//hold current deconstructor in list
	void (**deconstructor)(void) = &_DTOR_LIST__ ;
	
	//the first int is the number of deconstructors
	int total = *(int *)deconstructor ;
	
	//increment to first deconstructor
	deconstructor++ ;
	
	while(total) {
		(*deconstructor)();
		total--;
		deconstructor++;
	}
} 
