// MATCH-ONLY: the two sheet kind constants (itGenSheetKind in it/it_gen_archive.h) under the names the other units use.
struct VelaSheetKind {
    int m_kind;
    int m_index;
    VelaSheetKind(int kind, int index) : m_kind(kind), m_index(index) { }
};

VelaSheetKind lbl_27_bss_2E58(0xff, 0);
VelaSheetKind lbl_27_bss_2E60(0xff, 1);
