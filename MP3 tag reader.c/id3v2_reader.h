#ifndef ID3V2_READER_H
#define ID3V2_READER_H

#include "common.h"

// Reads ID3v2 header (currently just skips it)
Status read_id3v2_header(FILE *fp);

// Reads the six frames (TPE1, TIT2, TALB, TYER, TCON, COMM)
Status read_id3v2_frames(FILE *fp, ID3v2Metadata *meta);

// View mode: prints all tags neatly
void view_tags(FILE *fp);

#endif