#pragma once

// TODO: clean up: an intentionally empty header. Including it from wn_module_accesser_builder.h, together with the
// length of the WN_KINETIC_MANAGER_INSTANTIATED_... macro name, dodges the MWCC internal compiler error
// (CTemplateTools.c:256) in the ft_poke_trainer*.cpp units. Which lengths compile depends on the source path
// length, so the Windows checkout and the server CI worktree disagree; with this include both build at 149-156, 181-188 and 213-220 (scan after PR #1258).
