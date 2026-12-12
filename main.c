/*
Documentation:

Name        : Meenakshi Sujith
Student id  : 26018_105
Batch id    : 26018D
Start Date  : 25-09-2026
End Date    : 30-09-2026
Description : MP3 Tag Reader and Editor


PROJECT DESCRIPTION:

* The MP3 Tag Reader and Editor is a command-line application developed in C programming.
* It allows users to view and edit selected metadata information stored in an MP3 file.
* The project demonstrates the use of command-line arguments, file handling, structures,
  strings, dynamic memory allocation and byte-order conversion.
* The application uses binary file operations to read MP3 metadata and a temporary file
  to update the selected metadata without directly modifying the original file.


FUNCTIONS USED:

check_operation_type() :
→ Identifies the operation selected by the user such as Help, View or Edit.

read_and_validate_view_args() :
→ Validates the MP3 filename provided for the View operation.

check_file() :
→ Opens the MP3 file in binary read mode.

read_data() :
→ Reads and displays the supported MP3 metadata frames.

convert_little_en() :
→ Converts the frame size from the stored byte order to the required format.

compare_tag() :
→ Identifies the supported MP3 frame and displays its corresponding metadata label.

do_editing() :
→ Performs the editing operation using a temporary MP3 file.

copy_header() :
→ Copies the 10-byte ID3 header from the original MP3 file.

edit_tag() :
→ Replaces the selected metadata frame with the new content.

copy_remaining_data() :
→ Copies the remaining MP3 data from the source file to the temporary file.


FILES USED:

main.c :
→ Controls the command-line arguments and selects the required operation.

view.c :
→ Handles operation detection, MP3 file validation and viewing of metadata.

edit.c :
→ Handles editing of the selected metadata frame and temporary-file replacement.

mp3.h :
→ Defines the structures, enumerations, constants and function declarations
  shared by the project.


SUPPORTED MP3 TAGS:

TIT2 :
→ Title

TPE1 :
→ Artist

TALB :
→ Album

TYER :
→ Year

TCON :
→ Genre

COMM :
→ Comment


SAMPLE OUTPUT:

====================================================
                 VIEW OPERATION
====================================================

---------------- MP3 FILE DETAILS ----------------

Title      : Sunnysunny
Artist     : Yo Yo Honey Singh - [SongsPk.CC]
Album      : Yaariyan
Year       : 2013
Genre      : Bollywood Music - [SongsPk.CC]
Comment    : eng

---------------------------------------------------

*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3.h"

int main(int argc, char *argv[])
{
    /* Check minimum arguments */
    if (argc < 2)
    {
        printf("Error: Missing command-line arguments.\n");
        printf("Usage guide:\n");
        printf("  ./mp3 -h\n");
        printf("  ./mp3 -help\n");
        printf("  ./mp3 -v song.mp3\n");
        printf("  ./mp3 -e song.mp3 -t New Title\n");
        printf("  ./mp3 -e song.mp3 -A New Artist\n");
        printf("  ./mp3 -e song.mp3 -a New Album\n");
        printf("  ./mp3 -e song.mp3 -y 2026\n");
        printf("  ./mp3 -e song.mp3 -C New Comment\n");
        printf("  ./mp3 -e song.mp3 -c Rock\n");
        return 1;
    }

    // Determine operation
    OperationType operation;

    operation = check_operation_type(argv);

    /* ---------------- HELP OPERATION ---------------- */
    if (operation == help)
    {
        printf("\n====================================================\n");
        printf("                 HELP OPERATION\n");
        printf("====================================================\n\n");

        printf("Help - Available Options:\n");

        printf("  -h / -help                Display help\n");
        printf("  -v sample.mp3             View MP3 metadata\n");
        printf("  -e sample.mp3 -t Title    Edit Title\n");
        printf("  -e sample.mp3 -A Artist   Edit Artist\n");
        printf("  -e sample.mp3 -a Album    Edit Album\n");
        printf("  -e sample.mp3 -y Year     Edit Year\n");
        printf("  -e sample.mp3 -C Comment  Edit Comment\n");
        printf("  -e sample.mp3 -c Genre    Edit Genre\n");

        printf("\n====================================================\n");

        return 0;
    }

    /* ---------------- VIEW OPERATION ---------------- */
    else if (operation == view)
    {

        printf("\n====================================================\n");
        printf("                 VIEW OPERATION\n");
        printf("====================================================\n\n");
        // Check number of arguments
        if (argc != 3)
        {
            printf("Error: Incorrect number of arguments for view operation.\n");
            return 1;
        }

        // Create and initialize structure
        Audio_file audio_File;

        audio_File.fptr_mp3 = NULL;
        audio_File.new_fptr = NULL;
        audio_File.new_content = NULL;
        audio_File.new_fname = NULL;

        // Validate view arguments and read MP3 file name
        if (read_and_validate_view_args(argv, &audio_File) == failure)
        {
            return 1;
        }

        // Check and open MP3 file
        if (check_file(&audio_File) == failure)
        {
            return 1;
        }

        // Read MP3 metadata
        if (read_data(&audio_File) == failure)
        {
            return 1;
        }
    }

    /* ---------------- EDIT OPERATION ---------------- */
    else if (operation == edit)
    {
        printf("\n====================================================\n");
        printf("                 EDIT OPERATION\n");
        printf("====================================================\n\n");
        // Validate minimum arguments for Edit
        if (argc < 5)
        {
            printf("Error: Incorrect number of arguments for edit operation.\n");
            return 1;
        }

        // Create Audio_file structure
        Audio_file audio_File;

        // Initialize file pointers
        audio_File.fptr_mp3 = NULL;
        audio_File.new_fptr = NULL;
        audio_File.new_content = NULL;

        audio_File.src_fname = argv[2];
        audio_File.new_fname = "temp.mp3";

        // CHECK MP3 FILE NAME

        char *mp3 = strstr(argv[2], ".mp3");

        if (mp3 == NULL || strcmp(mp3, ".mp3") != 0)
        {
            printf("Error: Invalid MP3 filename.\n");
            return 1;
        }

        // MAP OPTION TO TAG

        if (strcmp(argv[3], "-t") == 0)
        {
            audio_File.tag_index = 0;
        }
        else if (strcmp(argv[3], "-A") == 0)
        {
            audio_File.tag_index = 1;
        }
        else if (strcmp(argv[3], "-a") == 0)
        {
            audio_File.tag_index = 2;
        }
        else if (strcmp(argv[3], "-y") == 0)
        {
            audio_File.tag_index = 3;
        }
        else if (strcmp(argv[3], "-c") == 0)
        {
            audio_File.tag_index = 4;
        }
        else if (strcmp(argv[3], "-C") == 0)
        {
            audio_File.tag_index = 5;
        }
        else
        {
            printf("Error: Invalid edit option.\n");
            return 1;
        }

        // FIND TOTAL TEXT LENGTH

        int total_length = 0;

        for (int i = 4; i < argc; i++)
        {
            total_length += strlen(argv[i]);

            if (i < argc - 1)
            {
                total_length++;
            }
        }

        // Allocate memory for new text
        audio_File.new_content = malloc(total_length + 1);

        if (audio_File.new_content == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return 1;
        }

        audio_File.new_content[0] = '\0';

        // COMBINE COMMAND-LINE WORDS

        for (int i = 4; i < argc; i++)
        {
            strcat(audio_File.new_content, argv[i]);

            if (i < argc - 1)
            {
                strcat(audio_File.new_content, " ");
            }
        }

        // PERFORM EDITING

        if (do_editing(&audio_File) == failure)
        {

            free(audio_File.new_content);
            return 1;
        }

        printf("Successfully updated MP3 file: '%s'\n",
               audio_File.src_fname);

        free(audio_File.new_content);
    }

    // UNSUPPORTED OPERATION

    else
    {
        printf("Error: Unsupported operation.\n");
        return 1;
    }

    return 0;
}
