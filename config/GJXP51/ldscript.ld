ENTRY(__start) 
PROVIDE (__stack = 0);
/* For some reason these two aren't emitted automatically */
PROVIDE (_ctors = 0x8028b1d8);
PROVIDE (_dtors = 0x8028b1dc);
PROVIDE (__builtin_new = 0x80138888);
PROVIDE (_vt.16CCollisionOctree = 0x802B1028);
PROVIDE (_15CollisionOctree.m_DebugCountForRayCastInLeaf = 0x802A64B0);
PROVIDE (_15CollisionOctree.m_DebugCountForSphereCastInLeaf = 0x802A64B4);
PROVIDE (_15CollisionOctree.m_DebugCountForSphereLeafCheck = 0x802A64A0);
PROVIDE (_15CollisionOctree.m_DebugCountForEarlyOutSphereLeafCheck = 0x802A64A4);
PROVIDE (_15CollisionOctree.m_DebugCountForRayLeafCheck = 0x802A64A8);
PROVIDE (_15CollisionOctree.m_DebugCountForEarlyOutRayLeafCheck = 0x802A64AC);
PROVIDE (ResetTargets__10CGeneralAi = 0x801CF960);
PROVIDE (empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator = 0x8024FACC);
PROVIDE (__cl__Ct8safe_ptr1Z6CActor = 0x8023F414);
PROVIDE (EndAttack__13CPlayerObject = 0x80197478);
PROVIDE (CalculateGlidingVelocity__13CPlayerObjectf = 0x8016AAAC);
PROVIDE (GXWGFifo = 0xCC008000);
/* Made by the CodeWarrior linker in retail; read by OSInit (fn_80030390) */
PROVIDE (_stack_addr = 0x80331580);
PROVIDE (__ArenaLo = 0x803315A0);
PROVIDE (__ArenaHi = 0x81780000);
PROVIDE (AttemptToHandleMightyGauntlets__13CPlayerObject = 0x80180578);
PROVIDE (Parse__10CSoundInfoPv = 0x8007E83C);
PROVIDE (__dt_t8safe_ptr1Z6CActor = 0x802257C0);
PROVIDE (__ct__vector_uint_ui = 0x80225A0C);
SECTIONS
{
	.comment :{ *(.comment)}
	.init	0x80003100	 : { *(.init)		} =0

	. =  ALIGN(16);
	.text      :
	{
		*(.text)
		*(.gnu.warning)
		*(.gnu.linkonce.t*)
	} =0
	. =  ALIGN(16);
	.ctorsdtors	  : 
	{ 
		__CTOR_LIST__ = .;
		*(.ctorsdtors)
		/* LONG(-1); */
		/* *(.ctors) */
		/* LONG(0);  */
		 /* __DTOR_LIST__ = .; */
		 /* LONG(-1); */
		/* *(.dtors) */
		/* LONG(0); */
	}

	. =  ALIGN(32);
	extabindex        :
	{
		*(extabindex)
	}

	. =  ALIGN(32);
	extab     :
	{
		*(extab)
	}
	 . =  ALIGN(8);
	.rodata	  : 
	{
		 *(.rodata) *(.gnu.linkonce.r*) *(.rodata.*)
	}
	. =  ALIGN(32);
	.data    :
	{
		*(.data)
		*(.data.*)
		*(.gnu.linkonce.d*)
	}
	. =  ALIGN(32);
	.bss       :
	{
		_f_bss = .;
		__bss_start = .;
		*(.dynbss)
		*(.bss)
		*(.bss.*)
		*(COMMON)
		__bss_end = .;
		_e_bss = .;
	}

	. =  ALIGN(32);
	.sdata	  :
	{ 

		 __SDATA_START__ = .;
		 _SDA_BASE_ = . + 0x8000; 
		 _SDA2_BASE_ = . + 0x18000;

		*(.sdata) 
		*(.sdata.*)
	}

	. =  ALIGN(8);
	.sbss      :
	{
		_f_sbss = .;
		__sbss_start = .;
		*(.sbss)
		*(.sbss.*)
		*(.scommon)
		*(.dynsbss)
		__sbss_end = .;
		_e_sbss = .;
		__SBSS_END__ = .;
	}
	_stack_end = .; /* HUH */
	. = ALIGN(32);		
	.sdata2   :
	{
		__SDATA2_START__ = .;
		 *(.sdata2)
		*(.sdata2.*)
	}

  .got2		  :  { *(.got2) }
		PROVIDE (_FIXUP_START_ = .);
  .fixup	  : { *(.fixup) }
		PROVIDE (_FIXUP_END_ = .);
		PROVIDE (_GOT2_END_ = .);
		PROVIDE (_GOT_START_ = .);
  .got		  : { *(.got) }
  .got.plt	  : { *(.got.plt) }
		PROVIDE (_GOT_END_ = .);

 
  .plt   : { *(.plt) }

	. = ALIGN(32);		
	. = . + 0x10000;	


	_stack_addr = .;
	. = . + 16;

	. = ALIGN(32) ;
	__ArenaLo = .;

	 /* . = 0x80380000;  HW1_DRIP */
	 . = 0x81780000; /*   HW1 or HW2 (Others ?)  */
	__ArenaHi = .;
	

  .stab 0 : { *(.stab) }
  .stabstr 0 : { *(.stabstr) }
  .debug          0 : { *(.debug) }
  .line           0 : { *(.line) }
  .debug_srcinfo  0 : { *(.debug_srcinfo) }
  .debug_sfnames  0 : { *(.debug_sfnames) }
  .debug_aranges  0 : { *(.debug_aranges) }
  .debug_pubnames 0 : { *(.debug_pubnames) }
  .debug_info     0 : { *(.debug_info) }
  .debug_abbrev   0 : { *(.debug_abbrev) }
  .debug_line     0 : { *(.debug_line) }
  .debug_frame    0 : { *(.debug_frame) }
  .debug_str      0 : { *(.debug_str) }
  .debug_loc      0 : { *(.debug_loc) }
  .debug_macinfo  0 : { *(.debug_macinfo) }
  .debug_weaknames 0 : { *(.debug_weaknames) }
  .debug_funcnames 0 : { *(.debug_funcnames) }
  .debug_typenames 0 : { *(.debug_typenames) }
  .debug_varnames  0 : { *(.debug_varnames) }
}
