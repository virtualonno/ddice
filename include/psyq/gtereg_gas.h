/* PlayStation GTE (COP2) data/control register names and command operands. */
#ifndef _PSYQ_GTEREG_GAS_H_
#define _PSYQ_GTEREG_GAS_H_

/* GTE data registers (lwc2 / swc2 / mfc2 / mtc2). */
#define C2_VXY0		$0
#define C2_VZ0		$1
#define C2_VXY1		$2
#define C2_VZ1		$3
#define C2_VXY2		$4
#define C2_VZ2		$5
#define C2_RGB		$6
#define C2_OTZ		$7
#define C2_IR0		$8
#define C2_IR1		$9
#define C2_IR2		$10
#define C2_IR3		$11
#define C2_SXY0		$12
#define C2_SXY1		$13
#define C2_SXY2		$14
#define C2_SXYP		$15
#define C2_SZ0		$16
#define C2_SZ1		$17
#define C2_SZ2		$18
#define C2_SZ3		$19
#define C2_RGB0		$20
#define C2_RGB1		$21
#define C2_RGB2		$22
#define C2_MAC0		$24
#define C2_MAC1		$25
#define C2_MAC2		$26
#define C2_MAC3		$27
#define C2_IRGB		$28
#define C2_ORGB		$29
#define C2_LZCS		$30
#define C2_LZCR		$31

/* GTE control registers (cfc2 / ctc2). */
#define C2_FLAG		$31

/* GTE 25-bit COP2 command operands (cop2 GTE_*). */
#define GTE_RTPS	0x0180001
#define GTE_RTPT	0x0280030
#define GTE_NCDS	0x0e80413
#define GTE_NCCS	0x108041b
#define GTE_NCLIP	0x1400006
#define GTE_AVSZ3	0x158002d
#define GTE_AVSZ4	0x168002e

#endif /* _PSYQ_GTEREG_GAS_H_ */
