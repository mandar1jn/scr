#include "revolution/base/PPCArch.h"

asm u32 PPCMfmsr(void) {
    // clang-format off
    nofralloc
    mfmsr r3
    blr
    // clang-format on
}

asm void PPCMtmsr(register u32 val) {
    // clang-format off
    nofralloc
    mtmsr val
    blr
    // clang-format on
}

asm u32 PPCMfhid0(void) {
    // clang-format off
    nofralloc
    mfhid0 r3
    blr
    // clang-format on
}

asm void PPCMthid0(register u32 val) {
    // clang-format off
    nofralloc
    mthid0 val
    blr
    // clang-format on
}

asm u32 PPCMfl2cr() {
    // clang-format off
    nofralloc
    mfspr r3, L2CR
    blr
    // clang-format on
}

asm void PPCMtl2cr(register u32 newL2cr) {
    // clang-format off
    nofralloc
    mtspr L2CR, newL2cr
    blr
    // clang-format on
}

__declspec(weak) asm void PPCMtdec(register u32 newDec) {
    // clang-format off
    nofralloc
    mtdec newDec
    blr
    // clang-format on
}

asm void PPCSync() {
    // clang-format off
    nofralloc
    sc
    blr
    // clang-format on
}

__declspec(weak) asm void PPCHalt() {
    // clang-format off
	nofralloc
	sync

loop:
	nop
	li r3, 0
	nop
	b loop
    // clang-format on
}

asm void PPCMtmmcr0(register u32 newMmcr0) {
    // clang-format off
    nofralloc
    mtspr MMCR0, newMmcr0
    blr
    // clang-format on
}

asm void PPCMtmmcr1(register u32 newMmcr1) {
    // clang-format off
    nofralloc
    mtspr MMCR1, newMmcr1
    blr
    // clang-format on
}

asm void PPCMtpmc1(register u32 newPmc1) {
    // clang-format off
    nofralloc
    mtspr PMC1, newPmc1
    blr
    // clang-format on
}

asm void PPCMtpmc2(register u32 newPmc2) {
    // clang-format off
    nofralloc
    mtspr PMC2, newPmc2
    blr
    // clang-format on
}

asm void PPCMtpmc3(register u32 newPmc3) {
    // clang-format off
    nofralloc
    mtspr PMC3, newPmc3
    blr
    // clang-format on
}

asm void PPCMtpmc4(register u32 newPmc4){
    // clang-format off
    nofralloc
    mtspr PMC4, newPmc4
    blr
    // clang-format on
} u32 PPCMffpscr() {
    // clang-format off
    union FpscrUnion m;

    asm {
        mffs fp31
        stfd fp31, m.f;
    }

    return m.u.fpscr;
    // clang-format on
}

void PPCMtfpscr(register u32 newFPSCR) {
    // clang-format off
    union FpscrUnion m;

    asm {
        li    r4, 0
        stw   r4, m.u.fpscr_pad;
        stw   newFPSCR, m.u.fpscr
        lfd   fp31, m.f
        mtfsf 0xff, fp31
    }
    // clang-format on
}

asm u32 PPCMfhid2() {
    // clang-format off
    nofralloc
    mfspr r3, HID2
    blr
    // clang-format on
}

asm void PPCMthid2(register u32 newhid2) {
    // clang-format off
    nofralloc
    mtspr HID2, newhid2
    blr
    // clang-format on
}

asm u32 PPCMfwpar() {
    // clang-format off
    nofralloc
    sync
    mfspr r3, WPAR
    blr
    // clang-format on
}

asm void PPCMtwpar(register u32 newwpar) {
    // clang-format off
    nofralloc
    mtspr WPAR, newwpar
    blr
    // clang-format on
}

void PPCDisableSpeculation(void) {
    // clang-format off
    PPCMthid0(PPCMfhid0() | HID0_SPD);
    // clang-format on
}

asm void PPCSetFpNonIEEEMode() {
    // clang-format off
	nofralloc
	mtfsb1 29
	blr
    // clang-format on
}

void OSReport(const char* msg, ...); // TODO: Replace with header include

void PPCMthid4(register u32 newhid4) {
    // clang-format off
	if((newhid4 & 0x80000000) != 0)
	{
		asm {
			mtspr HID4, newhid4
		}
	} else {
		OSReport("H4A should not be cleared because of Broadway errata.\n");
		newhid4 |= 0x80000000;
		asm {
			mtspr HID4, newhid4
		}
	}
    // clang-format on
}
