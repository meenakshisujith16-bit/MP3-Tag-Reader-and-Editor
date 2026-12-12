#include <stdio.h>
#include "mp3.h"
#include <string.h>
#include <stdlib.h>

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-v") == 0)
    {
        return view;
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        return edit;
    }
    else if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "-help") == 0)
    {
        return help;
    }
    else
    {
        return unsupported;
    }
}

Status read_and_validate_view_args(char *argv[], Audio_file *audio_File)
{
    char *mp3 = strstr(argv[2], ".mp3");

    if (mp3 == NULL || strcmp(mp3, ".mp3") != 0)
    {
        printf("Error: Invalid MP3 filename.\n");
        return failure;
    }

    audio_File->src_fname = argv[2];

    return success;
}

Status check_file(Audio_file *audio_File)
{
    audio_File->fptr_mp3 = fopen(audio_File->src_fname, "rb");

    if (audio_File->fptr_mp3 == NULL)
    {
        printf("Error: Unable to open MP3 file.\n");
        return failure;
    }

    return success;
}
Status read_data(Audio_file *audio_File)
{
    // Move past the 10-byte ID3 header
    if (fseek(audio_File->fptr_mp3, 10, SEEK_SET) != 0)
    {
        printf("Error: Unable to seek to MP3 data.\n");
        fclose(audio_File->fptr_mp3);
        audio_File->fptr_mp3 = NULL;
        return failure;
    }

    printf("\n---------------- MP3 FILE DETAILS ----------------\n\n");

    for (int i = 0; i < MAX_TAGS; i++)
    {
        char buffer[5] = {0};

        // Read 4-byte frame ID
        if (fread(buffer, 4, 1, audio_File->fptr_mp3) != 1)
        {
            printf("Error: Unable to read frame ID.\n");
            fclose(audio_File->fptr_mp3);
            audio_File->fptr_mp3 = NULL;
            return failure;
        }

        buffer[4] = '\0';

        // Display frame name
        if (compare_tag(buffer) == failure)
        {
            printf("Error: Unknown frame ID.\n");
            fclose(audio_File->fptr_mp3);
            audio_File->fptr_mp3 = NULL;

            return failure;
        }

        // Read 4-byte frame size
        unsigned char size_bytes[4];

        if (fread(size_bytes, 1, 4, audio_File->fptr_mp3) != 4)
        {
            printf("Error: Unable to read frame size.\n");
            fclose(audio_File->fptr_mp3);
            audio_File->fptr_mp3 = NULL;
            return failure;
        }

        int size = convert_BigToLittleEndian(size_bytes);

        /* The frame contains flags and encoding
         information before the actual text.*/

        // Frame size must contain at least the encoding byte
        if (size < 1)
        {
            printf("Error: Invalid frame size.\n");
            fclose(audio_File->fptr_mp3);
            audio_File->fptr_mp3 = NULL;
            return failure;
        }

        if (fseek(audio_File->fptr_mp3, 3, SEEK_CUR) != 0)
        {
            printf("Error: Unable to skip frame flags and encoding.\n");
            fclose(audio_File->fptr_mp3);
            audio_File->fptr_mp3 = NULL;
            return failure;
        }

        char data[100];

        int actual_data_size = size - 1;
        int data_size = actual_data_size;

        if (data_size > 99)
        {
            data_size = 99;
        }

        if (fread(data, 1, data_size, audio_File->fptr_mp3) != data_size)
        {
            printf("Error: Unable to read frame data.\n");
            fclose(audio_File->fptr_mp3);
            audio_File->fptr_mp3 = NULL;
            return failure;
        }

        data[data_size] = '\0';

        if (actual_data_size > data_size)
        {
            if (fseek(audio_File->fptr_mp3,
                      actual_data_size - data_size,
                      SEEK_CUR) != 0)
            {
                printf("Error: Unable to skip remaining frame data.\n");
                fclose(audio_File->fptr_mp3);
                audio_File->fptr_mp3 = NULL;
                return failure;
            }
        }

        printf("%s\n", data);
    }

    printf("\n---------------------------------------------------\n");

    fclose(audio_File->fptr_mp3);

    return success;
}

int convert_BigToLittleEndian(unsigned char *size_of_tag)
{
    return ((unsigned int)size_of_tag[0] << 24) |
           ((unsigned int)size_of_tag[1] << 16) |
           ((unsigned int)size_of_tag[2] << 8) |
           (unsigned int)size_of_tag[3];
}

Status compare_tag(char *buffer)
{
    const char *arr[] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "COMM"};
    const char *name[] = {"Title", "Artist", "Album", "Year", "Genre", "Comment"};

    for (int j = 0; j < MAX_TAGS; j++)
    {
        if (strcmp(buffer, arr[j]) == 0)
        {
            printf("%-10s : ", name[j]);
            return success;
        }
    }

    return failure;
}
