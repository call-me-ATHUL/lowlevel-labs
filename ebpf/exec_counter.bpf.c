// SPDX-License-Identifier: GPL-2.0
// exec_counter.bpf.c — count execve() calls via syscall tracepoint.
#include <linux/bpf.h>
#include <bpf/bpf_helpers.h>

// Per-host counter (array of 1 u64).
struct {
	__uint(type, BPF_MAP_TYPE_ARRAY);
	__uint(max_entries, 1);
	__type(key, __u32);
	__type(value, __u64);
} exec_count SEC(".maps");

SEC("tracepoint/syscalls/sys_enter_execve")
int count_exec(struct trace_event_raw_sys_enter *ctx)
{
	__u32 zero = 0;
	__u64 *cnt = bpf_map_lookup_elem(&exec_count, &zero);
	if (cnt)
		__sync_fetch_and_add(cnt, 1);

	bpf_printk("execve: pid=%d comm=%s",
		   bpf_get_current_pid_tgid() >> 32,
		   bpf_get_current_comm(&zero, sizeof(zero)));
	return 0;
}

char LICENSE[] SEC("license") = "GPL";
