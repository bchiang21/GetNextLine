*This project has been created as part of the 42 curriculum by <login>.*

# get_next_line

## Description

**get_next_line** is a C function that reads a file descriptor line by line.
Each call to the function returns the next line from the file, including the
newline character (`\n`) if it exists. The function manages internal buffering
to handle partial reads and works correctly regardless of line length or buffer
size.

The main challenge of this project is handling memory correctly while preserving
state between function calls.

---

## Instructions

char *get_next_line(int fd);
Behavior
Returns the next line read from the file descriptor fd

Returns NULL when:

End of file is reached
An error occurs

Handles:
Files with or without trailing newline
Arbitrary line lengths
Multiple calls in sequence
Uses a static buffer to store leftover data between calls

Compilation
Compile with your project files and a buffer size definition:

cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
Usage Example

#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}

## Algorithm Overview
Persistent Storage

A static variable (stash) stores unread data between function calls.

## Reading the File
Data is read from the file descriptor in chunks of BUFFER_SIZE.
Reading continues until a newline (\n) is found or EOF is reached.

## Line Extraction
The line up to and including \n is extracted from the stash.
Remaining data is preserved for the next call.
Memory Management
All returned lines are dynamically allocated.
The caller is responsible for freeing each returned line.
Internal buffers are freed on error or EOF.

## Data Structures Used
Static char *stash
Stores accumulated data across function calls
Allows the function to resume reading correctly

## Error Handling
If read() returns -1, all allocated memory is freed and NULL is returned

If memory allocation fails, the function returns NULL

Invalid file descriptors are safely handled


## Resources
man 2 read
man 3 malloc
GNU C Library documentation
42 Network subject PDF

## Use of AI
AI was used for:

Concept clarification (buffering, static variables)
Algorithm reasoning and edge-case analysis
README structure and documentation clarity
All implementation decisions and code were written and validated by the student.

## Notes
BUFFER_SIZE significantly affects performance but not correctness

The function does not read the entire file at once

Works with standard input, files, and other file descriptors


