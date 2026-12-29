#include <linux/types.h>
#include <asm/barrier.h>
#include <asm/cacheflush.h>
#include <asm/memory.h>

#define VMM_32BIT_SMC_CALL_MAGIC	0x82000400
#define VMM_64BIT_SMC_CALL_MAGIC	0xC2000400

#define VMM_STACK_OFFSET		0x2000

#define VMM_MODE_AARCH32		0
#define VMM_MODE_AARCH64		1

int _vmm_goto_EL2(unsigned long magic, void *label, unsigned long offset,
		  unsigned long mode, void *base, unsigned long size);

static unsigned long hyp_params[4];

int vmm_init_kvm(phys_addr_t code, phys_addr_t boot_pgd_ptr,
		 phys_addr_t pgd_ptr, unsigned long hyp_stack_ptr,
		 unsigned long vector_ptr)
{
	hyp_params[0] = boot_pgd_ptr;
	hyp_params[1] = pgd_ptr;
	hyp_params[2] = hyp_stack_ptr;
	hyp_params[3] = vector_ptr;
	__flush_dcache_area(hyp_params, sizeof(hyp_params));
	dsb(sy);

	return _vmm_goto_EL2(VMM_64BIT_SMC_CALL_MAGIC, (void *)code,
			     VMM_STACK_OFFSET, VMM_MODE_AARCH64,
			     (void *)virt_to_phys(hyp_params), 0);
}
