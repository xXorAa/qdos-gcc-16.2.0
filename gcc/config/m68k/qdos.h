/* QDOS/SMS target, GCC 16.  Initial 68000 soft-float C port.
   SPDX-License-Identifier: GPL-3.0-or-later */
#define TARGET_QDOS 1
#undef TARGET_OS_CPP_BUILTINS
#define TARGET_OS_CPP_BUILTINS() do { builtin_define ("__QDOS__"); builtin_define ("QDOS"); builtin_define ("__MC68000__"); builtin_assert ("system=qdos"); } while (0)
#undef ASM_SPEC
#define ASM_SPEC ""
#undef LIB_SPEC
#define LIB_SPEC "-lc -lgcc"
#undef STARTFILE_SPEC
#define STARTFILE_SPEC ""
#undef ENDFILE_SPEC
#define ENDFILE_SPEC ""
#undef LINK_SPEC
#define LINK_SPEC ""
#undef LIBGCC_SPEC
#define LIBGCC_SPEC "-lgcc"
#undef PARM_BOUNDARY
#define PARM_BOUNDARY 16
#undef BIGGEST_FIELD_ALIGNMENT
#define BIGGEST_FIELD_ALIGNMENT 16
#undef PCC_BITFIELD_TYPE_MATTERS
#define PCC_BITFIELD_TYPE_MATTERS 0
#define STRUCTURE_SIZE_BOUNDARY 16
#define BITFIELD_NBYTES_LIMITED 1
#undef DEFAULT_PCC_STRUCT_RETURN
#define DEFAULT_PCC_STRUCT_RETURN 0
#undef CALL_USED_REGISTERS
#define CALL_USED_REGISTERS {1,1,1,0,0,0,0,0, 1,1,0,0,0,0,0,1, 1,1,1,0,0,0,0,0, 1}
#undef SIZE_TYPE
#define SIZE_TYPE "long unsigned int"
#undef PTRDIFF_TYPE
#define PTRDIFF_TYPE "long int"
#undef WCHAR_TYPE
#define WCHAR_TYPE "int"
#undef TEXT_SECTION_ASM_OP
#define TEXT_SECTION_ASM_OP "\t.sect\t.text"
#undef DATA_SECTION_ASM_OP
#define DATA_SECTION_ASM_OP "\t.sect\t.data"
#define BSS_SECTION_ASM_OP "\t.sect\t.bss"
#undef READONLY_DATA_SECTION_ASM_OP
#define READONLY_DATA_SECTION_ASM_OP "\t.sect\t.rom"
#undef GLOBAL_ASM_OP
#define GLOBAL_ASM_OP "\t.extern\t"
#undef ASM_COMMENT_START
#define ASM_COMMENT_START ";"
#undef ASM_APP_ON
#define ASM_APP_ON "; inline assembly\n"
#undef ASM_APP_OFF
#define ASM_APP_OFF "; compiler assembly\n"
#undef LOCAL_LABEL_PREFIX
#define LOCAL_LABEL_PREFIX ""
#undef ASM_OUTPUT_ALIGN
#define ASM_OUTPUT_ALIGN(F,L) do { if (L) fprintf(F,"\t.align %u\n",1U<<(L)); } while(0)
#undef ASM_OUTPUT_SKIP
#define ASM_OUTPUT_SKIP(F,S) fprintf(F,"\t.space %u\n",(unsigned)(S))
#undef ASM_OUTPUT_COMMON
#define ASM_OUTPUT_COMMON(F,N,S,R) do { switch_to_section(bss_section); targetm.asm_out.globalize_label(F,N); assemble_name(F,N); fprintf(F,":\n\t.space %u\n",(unsigned)(R)); } while(0)
#undef ASM_OUTPUT_LOCAL
#define ASM_OUTPUT_LOCAL(F,N,S,R) do { switch_to_section(bss_section); assemble_name(F,N); fprintf(F,":\n\t.space %u\n",(unsigned)(R)); } while(0)
#define ASM_OUTPUT_ASCII(F,P,N) do { for (unsigned q=0;q<(unsigned)(N);q++) fprintf(F,"\t.data1 %u\n",(unsigned)(unsigned char)(P)[q]); } while(0)
#undef ASM_OUTPUT_ADDR_VEC_ELT
#define ASM_OUTPUT_ADDR_VEC_ELT(F,V) asm_fprintf(F,"\t.data4 %LL%d\n",V)
#undef ASM_OUTPUT_ADDR_DIFF_ELT
#define ASM_OUTPUT_ADDR_DIFF_ELT(F,B,V,R) asm_fprintf(F,TARGET_LONG_JUMP_TABLE_OFFSETS ? "\t.data4 %LL%d-%LL%d\n" : "\t.data2 %LL%d-%LL%d\n",V,R)
#define ASM_OUTPUT_OPCODE(F,P) qdos_output_opcode(F,&(P))
#define DWARF2_DEBUGGING_INFO 0

#define JUMP_TABLES_IN_TEXT_SECTION 1
