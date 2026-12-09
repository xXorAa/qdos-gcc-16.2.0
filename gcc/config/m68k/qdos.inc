/* QDOS target helpers. SPDX-License-Identifier: GPL-3.0-or-later */
static void
qdos_file_start (void)
{
  fputs ("\t.sect\t.text\n\t.sect\t.rom\n\t.sect\t.data\n\t.sect\t.bss\n\t.sect\t.text\n", asm_out_file);
}
/* Keep zero-initialized storage in QDOS dataspace instead of the file.  */
static section *
qdos_select_section (tree decl, int reloc, unsigned HOST_WIDE_INT align)
{
  if (VAR_P (decl) && bss_initializer_p (decl))
    return bss_section;
  return default_select_section (decl, reloc, align);
}

void
qdos_output_opcode (FILE *f, const char **p)
{
  const char *s = *p;
  size_t n = strcspn(s, " \t\n");
  if (n == 6 && !strncmp(s,"link.w",6)) { fputs("link",f); *p += n; }
  else if (!strncmp (s, "mov%.", 5)) { fputs ("move", f); *p += 3; }
  else if (n == 3 && !strncmp(s,"jra",3)) { fputs("bra",f); *p += n; }
  else if (n == 4 && !strncmp(s,"jbsr",4)) { fputs("jsr",f); *p += n; }
  else if (n >= 3 && s[0]=='j' && s[1]=='b') { ++*p; }
  else if (n == 3 && s[0]=='j' && strncmp(s,"jmp",3) && strncmp(s,"jsr",3)) { fputc('b',f); ++*p; }
}
static void
qdos_init_libfuncs (void)
{
  set_optab_libfunc (smul_optab, SImode, "*.GXlmul");
  set_optab_libfunc (sdiv_optab, SImode, "*.GXldiv");
  set_optab_libfunc (udiv_optab, SImode, "*.GXuldiv");
  set_optab_libfunc (smod_optab, SImode, "*.GXlrem");
  set_optab_libfunc (umod_optab, SImode, "*.GXulrem");
  set_optab_libfunc (add_optab, SFmode, "*.GYsfadd");
  set_optab_libfunc (sub_optab, SFmode, "*.GYsfsub");
  set_optab_libfunc (smul_optab, SFmode, "*.GYsfmul");
  set_optab_libfunc (sdiv_optab, SFmode, "*.GYsfdiv");
  set_optab_libfunc (add_optab, DFmode, "*.GYdfadd");
  set_optab_libfunc (sub_optab, DFmode, "*.GYdfsub");
  set_optab_libfunc (smul_optab, DFmode, "*.GYdfmul");
  set_optab_libfunc (sdiv_optab, DFmode, "*.GYdfdiv");
  set_conv_libfunc (sext_optab, DFmode, SFmode, "*.GYsftodf");
  set_conv_libfunc (trunc_optab, SFmode, DFmode, "*.GYdftosf");
  set_conv_libfunc (sfloat_optab, SFmode, SImode, "*.GYsfltosf");
  set_conv_libfunc (sfloat_optab, DFmode, SImode, "*.GYdfltodf");
  set_conv_libfunc (sfix_optab, SImode, SFmode, "*.GYsftol");
  set_conv_libfunc (sfix_optab, SImode, DFmode, "*.GYdftol");
}
