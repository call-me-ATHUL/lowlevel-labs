// jit.c — x86-64 runtime code generation, W^X-safe.
// Write machine code in RW memory, mprotect to RX, then call it.
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

typedef long (*fn0)(void);
typedef long (*fn2)(long, long);

int main(void)
{
	// One page, read+write first (W^X: never RWX).
	unsigned char *code = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
				   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (code == MAP_FAILED) { perror("mmap"); return 1; }

	size_t off = 0;

	// f() = mov rax, 42 ; ret
	static const unsigned char f_bytes[] = {
		0x48, 0xC7, 0xC0, 42, 0, 0, 0,	// mov rax, 42
		0xC3				// ret
	};
	memcpy(code + off, f_bytes, sizeof(f_bytes));
	fn0 f = (fn0)(code + off);
	off += sizeof(f_bytes);

	// add2(a, b) = lea rax, [rdi+rsi] ; ret
	// No ADD opcode: the address-generation unit computes the sum.
	static const unsigned char add2_bytes[] = {
		0x48, 0x8D, 0x04, 0x37,	// lea rax, [rdi + rsi]
		0xC3			// ret
	};
	memcpy(code + off, add2_bytes, sizeof(add2_bytes));
	fn2 add2 = (fn2)(code + off);

	// Flip page to read+execute before calling.
	if (mprotect(code, 4096, PROT_READ | PROT_EXEC) != 0) {
		perror("mprotect"); return 1;
	}

	long r = f();
	printf("f()        -> %ld\n", r);
	printf("add2(7,35) -> %ld\n", add2(7, 35));

	munmap(code, 4096);
	return r == 42 ? 0 : 1;
}
