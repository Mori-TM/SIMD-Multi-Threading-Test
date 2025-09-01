#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <assert.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

//#include <vulkan/vulkan.h>

#define TRACK_MEMORY
#define CMA_STORE_DEBUG_NAME_IN_RAM

#include <DynamicArray/DynamicArray.h>

#ifdef TRACK_MEMORY
#include <MallocSucks/MallocSucks.h>
#define malloc s_malloc
#define calloc s_calloc
#define realloc s_realloc
#define free s_free
#endif

//#include <stb/stb_sprintf.h>
#include <stb/dxt/stb_dxt.c>
#include <stb/stb_image_resize.h>

#include <Wave/WaveMath.h>
#include <Wave/WaveMesh.h>
#include <Wave/WaveLoader.h>
//#include <Wave/WaveAudio.h>
#include <Wave/WaveLayer.h>
#include <Wave/WavePhysics.h>

#include <ThreadJob/ThreadJob.h>
#include <Json/Json.h>
#include <Base64/Base64.h>
#include <Md2Loader/Md2Loader.h>

#include "Raster.h"

#include "Window.h"
#include "Renderer.h"

#include <xmmintrin.h>

double GetExecutionTime(void (*Func)(void))
{
	struct timespec TimerStartTime;
	struct timespec TimerEndTime;

	timespec_get(&TimerStartTime, TIME_UTC);
	Func();
	timespec_get(&TimerEndTime, TIME_UTC);

	double Time = (double)((TimerEndTime.tv_sec) * 1000.0 + (TimerEndTime.tv_nsec) / 1000000.0) - ((TimerStartTime.tv_sec) * 1000.0 + (TimerStartTime.tv_nsec) / 1000000.0);

	return Time;
}

srDrawData dd;

void Measure()
{
	
	

	srGetBoundingBoxes(&dd);

	printf("t0: min: %f, %f; max: %f, %f\n", dd.boundingBoxes[0].min.x, dd.boundingBoxes[0].min.y, dd.boundingBoxes[0].max.x, dd.boundingBoxes[0].max.y);
	printf("t1: min: %f, %f; max: %f, %f\n", dd.boundingBoxes[dd.vertexCount - 3].min.x, dd.boundingBoxes[1].min.y, dd.boundingBoxes[1].max.x, dd.boundingBoxes[1].max.y);

}

int32_t main(int32_t argc, char** argv)
{
#ifdef TRACK_MEMORY
	s_init();
#endif
/*
	srDrawData dd;
	dd.indices = NULL;
	dd.indexCount = 0;

	dd.vertexCount = 6;
	dd.vertexSize = 4 * sizeof(float);
	dd.vertices = malloc(dd.vertexCount * dd.vertexSize);
	assert(dd.vertices != NULL);

	float* v = (float*)dd.vertices;
	v[0] = 12.0;
	v[1] = 24.0;
	v[2] = 0.0;
	v[3] = 0.0;
	v += 4;
	
	v[0] = 120.0;
	v[1] = 24.0;
	v[2] = 0.0;
	v[3] = 0.0;
	v += 4;

	v[0] = 11.0;
	v[1] = 110.0;
	v[2] = 0.0;
	v[3] = 0.0;
	v += 4;

	//t0: min: 11, 24; max: 120, 110


	v[0] = 230.0;
	v[1] = 50.0;
	v[2] = 0.0;
	v[3] = 0.0;
	v += 4;

	v[0] = 330.0;
	v[1] = 340.0;
	v[2] = 0.0;
	v[3] = 0.0;
	v += 4;

	v[0] = 110.0;
	v[1] = 180.0;
	v[2] = 0.0;
	v[3] = 0.0;
	v += 4;

	//t1: min: 110, 50; max: 330, 340


	dd.boundingBoxes = (srBoundingBox*)malloc(dd.vertexCount / 3 * sizeof(srBoundingBox));
	assert(dd.boundingBoxes != NULL);

	srGetBoundingBoxes(&dd);

	printf("t0: min: %f, %f; max: %f, %f\n", dd.boundingBoxes[0].min.x, dd.boundingBoxes[0].min.y, dd.boundingBoxes[0].max.x, dd.boundingBoxes[0].max.y);
	printf("t1: min: %f, %f; max: %f, %f\n", dd.boundingBoxes[1].min.x, dd.boundingBoxes[1].min.y, dd.boundingBoxes[1].max.x, dd.boundingBoxes[1].max.y);
*/

	dd.indices = NULL;
	dd.indexCount = 0;

	dd.vertexCount = 60000000;
	dd.vertexSize = 4 * sizeof(float);
	dd.vertices = malloc(dd.vertexCount * dd.vertexSize);
	assert(dd.vertices != NULL);

	if (!dd.vertices) exit(666);

	srand(213);

	float* v = (float*)dd.vertices;
	for (uint32_t i = 0; i < dd.vertexCount * 4; i++)
		v[i] = (float)rand();

	//t1: min: 110, 50; max: 330, 340


	dd.boundingBoxes = (srBoundingBox*)malloc(dd.vertexCount / 3 * sizeof(srBoundingBox));
	assert(dd.boundingBoxes != NULL);

	#define ITTERATIONS 1
	double Avg = 0.0;
	for (uint32_t i = 0; i < ITTERATIONS; i++)
	{
		float* v = (float*)dd.vertices;
		for (uint32_t i = 0; i < dd.vertexCount * 4; i++)
			v[i] = (float)rand();

		double time = GetExecutionTime(Measure);
		printf("Time %d: %f\n", i, time);
		Avg += time;
	}

	Avg /= (double)ITTERATIONS;
	printf("Average time: %f\n", Avg);

	return 0;

	WindowCreate();
	RendererCreate();
	
	RendererRun();	
	
	RendererDestroy();
	WindowDestroy();	

#ifdef TRACK_MEMORY
	s_checkForLeaks();
	s_destroy();
#endif

	return 0;
}
