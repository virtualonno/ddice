/* Return the confirmed title entry: 0..2 are game modes, 3 stores the puzzle selection, 4 opens the manual and 5 opens options. */
int confirm_title_menu_selection(short mode, short puzzle)
{
	switch (mode) {
	case 0: return 0;
	case 1: return 1;
	case 2: return 2;
	case 3: ginfo.stage = puzzle; return 3;
	case 4: return 4;
	case 5: return 5;
	}
}
