#ifndef COMMON_H
#define COMMON_H

// Status codes for success/failure
typedef enum {
    e_success,
    e_failure
} Status;

// Struct to hold the six tags you care about
typedef struct {
    char artist[128];   // TPE1
    char title[128];    // TIT2
    char album[128];    // TALB
    char year[8];       // TYER
    char genre[64];     // TCON
    char comment[256];  // COMM
} ID3v2Metadata;

#endif