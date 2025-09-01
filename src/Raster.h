#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include <stdbool.h>

#define SR_MIN(x, y) (((x) < (y)) ? (x) : (y))
#define SR_MAX(x, y) (((x) < (y)) ? (x) : (y))

#define SR_MIN3(x, y, z) (SR_MIN(SR_MIN(x, y), z))
#define SR_MAX3(x, y, z) (SR_MAX(SR_MAX(x, y), z))

typedef enum
{
	SR_FORMAT_R8 = 1,
	SR_FORMAT_R8G8B8 = 3,
	SR_FORMAT_R8G8B8A8 = 4,
} srFormat;

typedef struct
{
	uint32_t width;
	uint32_t height;
	srFormat format;
	size_t size;//size in bytes
	uint8_t* data;
} srBuffer;

bool srCreateBuffer(uint32_t width, uint32_t height, srFormat format, srBuffer* buf)
{
	buf->width = width;
	buf->height = height;
	buf->format = format;
	buf->size = width * height * format;
	buf->data = (uint8_t*)malloc(buf->size);

	return buf->data;
}

bool srResizeBuffer(uint32_t width, uint32_t height, srBuffer* buf)
{
	uint8_t* data = (uint8_t*)realloc(buf->data, width * height * buf->format);
	if (!data)
		return false;

	buf->width = width;
	buf->height = height;
	buf->size = width * height * buf->format;

	return true;
}

void srFreeBuffer(srBuffer* buf)
{
	free(buf->data);
}