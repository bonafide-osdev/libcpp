#include "iostream"
#include "types"

extern "C" {
	void release_startup_lock(void);
	void grab_startup_lock(void);
	thread_num get_console(void);
	void send_ipc(thread_num, u32, void *, size_t, void *, size_t);
	void receive_ipc(thread_num, u32, void *, size_t, void *, size_t);
	size_t strlen(const char *);
	void i_give_up(void);
	thread_num find_ipc_name(char *);
}
static void itoa(char *, int, int, bool);

display::display() {
	display::base = 10;
}

display::~display() {}

void display::putstr(const char *string) {
	grab_startup_lock();
	send_ipc(get_console(), 0, (void *)string, strlen(string), NULL, 0);
	release_startup_lock();
}

void display::putint(int i)
{
	char buf[33]; // biggest int is 32 digits long in binary
	
	itoa(buf, display::base, i, true);
	
	display::putstr(buf);
}

void display::putchar(char c)
{
	grab_startup_lock();
	send_ipc(get_console(), 0, &c, 1, NULL, 0);
	release_startup_lock();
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
