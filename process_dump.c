#include <stdio.h>
#include <stdint.h>

void bytes_to_ascii(char *src, size_t len, char *dst);
void hex_encode(const uint8_t *buff, size_t buffsize, char *hex_buff);
void columnize_hexdump(char *hex_buff, size_t hex_buffsize, char *spaced_dump);

// process_dump() consumes stdin and returns it to stdout as a hex dump with the number of specified columns.
int process_dump(int n_columns)
{
    uint8_t buff[n_columns * 2];
    size_t bytes_read;
    char hex_buff[sizeof(buff) * 2];
    int hex_buff_size = sizeof(hex_buff);
    int byte_index = 0;
    char spaced_dump[sizeof(hex_buff) + (n_columns - 1) + 1];
    char ascii[sizeof(buff) + 1];

    int lines = 0;
    // iterate over stdin, craft lines and print them to stdout
    while ((bytes_read = fread(buff, 1, sizeof(buff), stdin)) == sizeof(buff))
    {
        // a. encode buffer to hex
        hex_encode(buff, bytes_read, hex_buff);

        // b. convert hex buffer into a string with columns
        columnize_hexdump(hex_buff, sizeof(hex_buff), spaced_dump);

        // c. create the ascii printable representation of the buffer
        bytes_to_ascii(buff, bytes_read, ascii);

        // d. print to stdout
        fprintf(stdout, "%08x (%04d) | %s | %s\n", byte_index, byte_index, spaced_dump, ascii);

        // e. keep track of the byte index we're printing and the number of lines
        byte_index += n_columns * 2;
        lines += 1;
    }

    if (bytes_read == 0)
    {
        return 0;
    }

    // handle the case where there was either a last partial read or an error while reading.
    // In any case the buffer is partial and needs flushing.
    int err;
    if ((err = ferror(stdin)) == EOF || feof(stdin))
    {
        // a. encode all the buffer; we'll get rid of garbage values on the hex encoding ->
        hex_encode(buff, sizeof(buff), hex_buff);

        // -> here by padding it with whitespaces
        for (int i = bytes_read * 2; i < sizeof(hex_buff); ++i)
        {
            hex_buff[i] = ' ';
        }

        // b. proceed as usual
        columnize_hexdump(hex_buff, sizeof(hex_buff), spaced_dump);
        bytes_to_ascii(buff, bytes_read, ascii);
        if (lines == 0) {
            int effective_columns = (bytes_read*2+2)/4;
            int effective_spaces = effective_columns - 1;
            spaced_dump[bytes_read*2+effective_spaces] = '\0'; // trim the hex dump in case it's just one line and there's not enough bytes for desired columns...
        }
        fprintf(stdout, "%08x (%04d) | %s | %s\n", byte_index, byte_index, spaced_dump, ascii);
        return 0;
    }
    else
    {
        return err;
    }
}

// hex_encode() copies the buffer buff[] encoding it to hex characters into hex_buff[]
void hex_encode(const uint8_t *buff, size_t buffsize, char *hex_buff)
{
    static const char hex_map[] = "0123456789abcdef";
    int i = 0;
    int j = 0;
    for (; i < buffsize; ++i)
    {
        hex_buff[j] = hex_map[buff[i] >> 4];
        hex_buff[j + 1] = hex_map[buff[i] & 0x0F];
        j += 2;
    }
}

// columnize_hexdump() copies the buffer buff[] and injects spaces to make the columns into spaced_dump[].
// It converts spaced_dump[] into a string with the sentinel value \0 for safe printing.
void columnize_hexdump(char *hex_buff, size_t hex_buffsize, char *spaced_dump)
{
    int i = 0; // spaced dump iterator
    int j = 0; // buffer iterator which doesn't increment monotonically on iteration
    for (; j < hex_buffsize; i++)
    {
        if ((i + 1) % 5 == 0 && i > 0)
        {
            spaced_dump[i] = ' ';
        }
        else
        {
            spaced_dump[i] = hex_buff[j++];
        }
    }
    spaced_dump[i] = '\0';
}

// bytes_to_ascii() copies src[] into dst[] as a printable string
// with the ASCII representation of the given bytes.
void bytes_to_ascii(char *src, size_t len, char *dst)
{
    int i;
    for (i = 0; i < len; i++)
    {
        if ((uint8_t)src[i] >= 32 && (uint8_t)src[i] <= 126)
        {
            dst[i] = src[i];
        }
        else
        {
            dst[i] = '.';
        }
    }
    dst[len] = '\0';
}