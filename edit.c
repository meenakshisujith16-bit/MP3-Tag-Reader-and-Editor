#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"

Status do_editing(Audio_file *audio_File)
{
    // Open original MP3 file
    audio_File->fptr_mp3 = fopen(audio_File->src_fname, "rb");

    if (audio_File->fptr_mp3 == NULL)
    {
        printf("Error: Unable to open source MP3 file.\n");
        return failure;
    }

    // Open temporary file
    audio_File->new_fptr = fopen(audio_File->new_fname, "wb");

    if (audio_File->new_fptr == NULL)
    {
        printf("Error: Unable to create temporary file.\n");
        fclose(audio_File->fptr_mp3);
        return failure;
    }

    // Copy 10-byte ID3 header
    if (copy_header(audio_File) == failure)
    {
        fclose(audio_File->fptr_mp3);
        fclose(audio_File->new_fptr);

        // Remove incomplete temporary file
        remove(audio_File->new_fname);

        return failure;
    }

    // Edit the selected metadata tag
    if (edit_tag(audio_File) == failure)
    {
        fclose(audio_File->fptr_mp3);
        fclose(audio_File->new_fptr);

        // Remove incomplete temporary file
        remove(audio_File->new_fname);

        return failure;
    }

    // Copy remaining MP3 audio data
    if (copy_remaining_data(audio_File->fptr_mp3, audio_File->new_fptr) == failure)
    {
        fclose(audio_File->fptr_mp3);
        fclose(audio_File->new_fptr);

        // Remove incomplete temporary file
        remove(audio_File->new_fname);

        return failure;
    }

    // Close both files
    fclose(audio_File->fptr_mp3);
    fclose(audio_File->new_fptr);

    // Remove original MP3 file
    if (remove(audio_File->src_fname) != 0)
    {
        printf("Error: Unable to remove original file.\n");

        // Remove temporary file if original could not be removed
        remove(audio_File->new_fname);

        return failure;
    }

    // Rename temporary file to original filename
    if (rename(audio_File->new_fname, audio_File->src_fname) != 0)
    {
        printf("Error: Unable to rename temporary file.\n");
        return failure;
    }

    return success;
}

Status copy_header(Audio_file *audio_File)
{
    char header[10];

    if (fread(header, 1, 10, audio_File->fptr_mp3) != 10)
    {
        printf("Error: Unable to read MP3 header.\n");
        return failure;
    }

    if (fwrite(header, 1, 10, audio_File->new_fptr) != 10)
    {
        printf("Error: Unable to copy MP3 header.\n");
        return failure;
    }

    return success;
}

Status edit_tag(Audio_file *audio_File)
{
    const char *tags[] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "COMM"};
    int tag_found = 0;
    for (int i = 0; i < MAX_TAGS; i++)
    {
        char tag[5];
        int size;
        char flags[2];

        /* Read frame ID */
        if (fread(tag, 1, 4, audio_File->fptr_mp3) != 4)
        {
            printf("Error: Unable to read frame ID.\n");
            return failure;
        }
        tag[4] = '\0';

        /* Read frame size */
        if (fread(&size, 1, 4, audio_File->fptr_mp3) != 4)
        {
            printf("Error: Unable to read frame size.\n");
            return failure;
        }

        /* Convert frame size */
        if (convert_little_end((char *)&size) == failure)
        {
            return failure;
        }

        /* Read flags */
        if (fread(flags, 1, 2, audio_File->fptr_mp3) != 2)
        {
            printf("Error: Unable to read frame flags.\n");
            return failure;
        }

        /* Check whether this is the selected frame */
        if (strcmp(tag, tags[audio_File->tag_index]) == 0)
        {
            tag_found = 1;
            // Calculate new frame size
            int new_size = strlen(audio_File->new_content) + 1;

            // Write Frame ID
            if (fwrite(tag, 1, 4, audio_File->new_fptr) != 4)
            {
                return failure;
            }

            // Convert new size before writing
            convert_little_end((char *)&new_size);

            // Write new frame size
            if (fwrite(&new_size, 1, 4, audio_File->new_fptr) != 4)
            {
                return failure;
            }

            // Write flags
            if (fwrite(flags, 1, 2, audio_File->new_fptr) != 2)
            {
                return failure;
            }

            char encoding = 0;

            if (fwrite(&encoding, 1, 1, audio_File->new_fptr) != 1)
            {
                return failure;
            }

            if (fwrite(audio_File->new_content, 1,
                       strlen(audio_File->new_content),
                       audio_File->new_fptr) != strlen(audio_File->new_content))
            {
                return failure;
            }

            /* Skip old frame data */
            if (fseek(audio_File->fptr_mp3, size, SEEK_CUR) != 0)
            {
                return failure;
            }
        }
        else
        {
            // Write unchanged frame ID
            if (fwrite(tag, 1, 4, audio_File->new_fptr) != 4)
            {
                return failure;
            }

            /*
             * Convert a copy back before writing it.
             */

            int original_size = size;

            convert_little_end((char *)&original_size);

            /* Write unchanged frame size */
            if (fwrite(&original_size, 1, 4,
                       audio_File->new_fptr) != 4)
            {
                return failure;
            }

            /* Write unchanged flags */
            if (fwrite(flags, 1, 2,
                       audio_File->new_fptr) != 2)
            {
                return failure;
            }

            // Allocate memory old for frame data
            char *data = malloc(size);

            if (data == NULL)
            {
                printf("Error: Memory allocation failed.\n");
                return failure;
            }

            // Read old frame data
            if (fread(data, 1, size, audio_File->fptr_mp3) != size)
            {
                free(data);
                printf("Error: Unable to read frame data.\n");
                return failure;
            }

            // Write old frame data
            if (fwrite(data, 1, size, audio_File->new_fptr) != size)
            {
                free(data);
                printf("Error: Unable to write frame data.\n");
                return failure;
            }

            free(data);
        }
    }
    if (tag_found == 0)
    {
        printf("Error: Selected tag was not found.\n");
        return failure;
    }

    return success;
}

Status convert_little_end(char *size)
{
    char temp;

    temp = size[0];
    size[0] = size[3];
    size[3] = temp;

    temp = size[1];
    size[1] = size[2];
    size[2] = temp;

    return success;
}

Status copy_remaining_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[1024];
    int bytes_read;

    while ((bytes_read = fread(buffer, 1, 1024, fptr_src)) > 0)
    {
        if (fwrite(buffer, 1, bytes_read, fptr_dest) != bytes_read)
        {
            return failure;
        }
    }

    return success;
}