#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <sys/types.h>

#define LINE_CHUNK 4096

ssize_t getline(char **line, size_t *len, FILE *file)
{
	size_t used = 0;
	int c;

	if (line == NULL || len == NULL) {
		errno = EINVAL;
		return -1;
	}

	if (*line == NULL)
		*len = 0;

	while ((c = fgetc(file)) != EOF) {
		if (*len < used + 2) {
			char *new_line;

			if (*len > SSIZE_MAX - LINE_CHUNK) {
				errno = EOVERFLOW;
				return -1;
			}

			new_line = realloc(*line, *len + LINE_CHUNK);
			if (new_line == NULL)
				return -1;

			*line = new_line;
			*len += LINE_CHUNK;
		}

		(*line)[used++] = c;
		if (c == '\n')
			break;
	}

	if (used)
		(*line)[used] = '\0';
	if (!used || ferror(file))
		return -1;

	return used;
}
