#include "iostream"
#include "types"
#include "locks.h"
#include "diag.h"
#include "os.h"
#include "string.h"
#include "console.h"

static void itoa(char *, int, int, bool);

display::display() {
	display::base = 10;
}

display::~display() {}

void display::putstr(const char *string) {
	//grab_startup_lock();
	// the console wants CODE_console_print and a terminated string
	send_ipc(get_console(), CODE_console_print, (void *)string, strlen(string) + 1, NULL, 0);
	//release_startup_lock();
}

void display::putint(int i)
{
	char buf[33]; // biggest int is 32 digits long in binary
	
	itoa(buf, display::base, i, true);
	
	display::putstr(buf);
}

void display::putchar(char c)
{
	//grab_startup_lock();
	char str[2] = { c, 0 };
	send_ipc(get_console(), CODE_console_print, str, 2, NULL, 0);
	//release_startup_lock();
}

void display::setbase(int i)
{
	if(i >= 2 && i <= 36)
		display::base = i;
}

// buf = destination
// base = which base, goes from 2(binary) to 36?
// d = number to convert
// sign = is the number signed or unsigned?
static void itoa(char *buf, int base, int d, bool sign)
{
	char *p = buf;
	char *p1, *p2;
	unsigned long ud = d;

	/* If signed number and D is minus, put `-' in the head.  */
	if (sign && d < 0) {
		*p++ = '-';
		buf++;
		ud = -d;
	}

	/* Divide UD by DIVISOR until UD == 0.  */
	do {
		int remainder = ud % base;
		*p++ = (remainder < 10) ? remainder + '0' : remainder + 'A' - 10;
	} while (ud /= base);

	/* Terminate BUF.  */
	*p = 0;

	/* Reverse BUF.  */
	p1 = buf;
	p2 = p - 1;
	while (p1 < p2) {
		char tmp = *p1;
		*p1 = *p2;
		*p2 = tmp;
		p1++;
		p2--;
	}
}

namespace std
{
	char endl = '\n';
	ostream cout;
}
