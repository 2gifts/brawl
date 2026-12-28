// Data-only unit: sora_menu_main .data 0x838 to 0x8A8.
// HYPOTHESIS: these tables sit in front of the data of ty_fig_table.cpp but are not addressed through its data base,
// and ty_seal_list.cpp uses the digits too, so they belong to a file of their own. Its code is not identified.

// Two wide signs (UTF-8): the wave dash and the sign before the count of a trophy.
const char* g_tyFigWideSigns[2] = { "\xEF\xBD\x9E", "\xC3\x97" };

// The wide digits 0 to 9, the wide slash and the wide space (UTF-8).
const char* g_tyFigWideDigits[12] = {
    "\xEF\xBC\x90", "\xEF\xBC\x91", "\xEF\xBC\x92", "\xEF\xBC\x93", "\xEF\xBC\x94", "\xEF\xBC\x95",
    "\xEF\xBC\x96", "\xEF\xBC\x97", "\xEF\xBC\x98", "\xEF\xBC\x99", "\xEF\xBC\x8F", "\xE3\x80\x80",
};
