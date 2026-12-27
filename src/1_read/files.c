/* files.c: which kinds of file this step has.
 * In:     nothing
 * Out:    their marks, versions and names
 * Test:   tests/1_read/test_read.c */
#include "files.h"

const struct file_kind PEOPLE_FILE = { "SUN PEOP", 1, "a file of the people that SAM 3.1 found" };
const struct file_kind OUTLINES_FILE = { "SUN OUTL", 1, "a file of the dancers' outlines" };
const struct file_kind TASK_FILE = { "SUN TASK", 1, "a task for GEM-X" };
const struct file_kind BODY_FILE = { "SUN GEMX", 1, "a body that GEM-X read" };
const struct file_kind READING_FILE = { "SUN READ", 1, "a reading" };
