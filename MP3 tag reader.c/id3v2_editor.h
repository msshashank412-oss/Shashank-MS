#ifndef ID3V2_EDITOR_H
#define ID3V2_EDITOR_H

#include "common.h"

// Function prototype for editing a tag
// Parameters:
//   tag_option -> command line option (-a, -A, -y, -c, -t, -m)
//   new_value  -> string to replace the old tag value
//   filename   -> MP3 file to edit
Status edit_tag(const char *tag_option, const char *new_value, const char *filename);

#endif