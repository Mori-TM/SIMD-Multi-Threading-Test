uint32_t currentBuffer = 0;
srBuffer displayBuffers[2];

uint32_t threadCount = 1;
SDL_Thread** threads = NULL;
typedef struct
{
	uint32_t start;
	uint32_t end;

	SDL_Semaphore* workSemaphore;
    SDL_Semaphore* doneSemaphore;

	srBuffer* displayBuffer;
} ThreadData;

ThreadData* threadData = NULL;

bool appRun = true;

int colorGradient(void* data)
{
	ThreadData* d = (ThreadData*)data;

	while (appRun)
	{
		SDL_WaitSemaphore(d->workSemaphore);

		d->start = SDL_min(d->start, wnd.height);
		d->end = SDL_min(d->end, wnd.height);

	//	for (uint32_t i = 0; i < 500; i++)
		{
			/*
			for (uint32_t y = d->start; y < d->end; y++)
			{
				uint8_t r = (127.0f * sinf((float)y * 0.001 + SDL_GetTicks() * 0.001f) + 127.0f);
				uint8_t g = (127.0f * cosf((float)y * 0.001 + SDL_GetTicks() * 0.002f) + 127.0f);
				uint8_t b = (127.0f * sinf((float)y * 0.001 + SDL_GetTicks() * 0.003f) + 127.0f);

				uint32_t pack = ((uint32_t)r << 24) | ((uint32_t)g << 16) | ((uint32_t)b << 8) | (uint32_t)255;
				
				

				for (uint32_t x = 0; x < wnd.width; x++)
				{
					uint32_t* p = ((uint32_t*)d->displayBuffer->data) + x + y * wnd.width;
					*p = pack;
				}
			}
				*/

				float t = SDL_GetTicks() * 0.001f;
				float y_factor = d->start * 0.001f;

				for (uint32_t y = d->start; y < d->end; y++, y_factor += 0.001f)
				{
					uint8_t r = (uint8_t)(127.0f * sinf(y_factor + t) + 127.0f);
					uint8_t g = (uint8_t)(127.0f * cosf(y_factor + t * 2.0f) + 127.0f);
					uint8_t b = (uint8_t)(127.0f * sinf(y_factor + t * 3.0f) + 127.0f);

					uint32_t pack = ((uint32_t)255 << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;

					uint32_t* row = ((uint32_t*)d->displayBuffer->data) + y * wnd.width;
					// Fill row in 8-pixel blocks using AVX2
					__m256i pixels = _mm256_set1_epi32(pack);
					uint32_t x = 0;
					for (; x + 7 < wnd.width; x += 8)
					{
						_mm256_storeu_si256((__m256i*)(row + x), pixels);
					}

					// Fill remaining pixels
					for (; x < wnd.width; x++)
					{
						row[x] = pack;
					}
				}
		}
		

		SDL_SignalSemaphore(d->doneSemaphore);
	}
	

	return 0;
}

typedef struct
{
	union
	{
		float x;
		float u;
		float s;
		float r;
	};

	union
	{
		float y;
		float t;
		float v;
		float g;
	};
} srVec2;

typedef union
{
	__m128 Fast;

	float Arr[4];

	struct
	{
		float x;
		float y;
		float z;
		float w;
	};

	struct
	{
		float r;
		float g;
		float b;
		float a;
	};

	struct
	{
		float u;
		float v;
	};

	struct
	{
		float s;
		float t;
	};

} srVec4;

typedef struct
{
	srVec2 min;
	srVec2 max;
} srBoundingBox;

typedef struct
{
	uint32_t vertexCount;
	uint32_t vertexSize;
	void* vertices;

	uint32_t indexCount;
	uint32_t* indices;

	srBoundingBox* boundingBoxes;//as many as triangles
} srDrawData;

typedef struct
{
	uint32_t startX;
	uint32_t startY;
	uint32_t endX;
	uint32_t endY;
	
	uint32_t vertexCount;
	uint32_t vertexSize;
	void* vertices;

	uint32_t indexCount;
	uint32_t* indices;

	srBuffer* buffer;
} srTileData;

void srRasterizeTile(srTileData* data)
{
	const uint32_t triCount = data->vertexCount / 3;

	for (uint32_t i = 0; i < triCount; i++)
	{
		
	}
}

void srGetMinMax(__m128 v0, __m128 v1, __m128 v2, __m128* vMin, __m128* vMax)
{ 
	*vMin = _mm_min_ps(v0, v1);
	*vMin = _mm_min_ps(*vMin, v2);

	*vMax = _mm_max_ps(v0, v1);
	*vMax = _mm_max_ps(*vMax, v2);
}

void srGetBoundingBoxes(srDrawData* dd)
{
	if (dd->indices == NULL || dd->indexCount == 0)
	{
		uint32_t TriangleCount = dd->vertexCount / 3;

		bool divisible2 = (TriangleCount % 2 == 0 ? true : false);

		if (!divisible2)
			dd->vertexCount -= 3;
		
		uint32_t box = 0;

		uint32_t i = 0;
		for (; i < dd->vertexCount; i += 6)
		{
			float* v0 = (float*)((uint8_t*)dd->vertices + i * dd->vertexSize);
			float* v1 = (float*)((uint8_t*)dd->vertices + (i + 1) * dd->vertexSize);
			float* v2 = (float*)((uint8_t*)dd->vertices + (i + 2) * dd->vertexSize);

			float* v3 = (float*)((uint8_t*)dd->vertices + (i + 3) * dd->vertexSize);
			float* v4 = (float*)((uint8_t*)dd->vertices + (i + 4) * dd->vertexSize);
			float* v5 = (float*)((uint8_t*)dd->vertices + (i + 5) * dd->vertexSize);

		//	__m128 m0 = _mm_setr_ps(v0[0], v0[1], v1[0], v1[1]);
		//	__m128 m1 = _mm_setr_ps(v2[0], v2[1], v3[0], v3[1]);
		//	__m128 m2 = _mm_setr_ps(v4[0], v4[1], v5[0], v5[1]);

			//Z Y X W

			__m128 m0 = _mm_setr_ps(v0[0], v0[1], v3[0], v3[1]);
			__m128 m1 = _mm_setr_ps(v1[0], v1[1], v4[0], v4[1]);
			__m128 m2 = _mm_setr_ps(v2[0], v2[1], v5[0], v5[1]);

			__m128 min; 
			__m128 max; 
			srGetMinMax(m0, m1, m2, &min, &max);

			srBoundingBox* bb0 = &dd->boundingBoxes[box++];
			srBoundingBox* bb1 = &dd->boundingBoxes[box++];
			__m128 hi = _mm_movehl_ps(min, min);  // [Z, Y, Z, Y] (top 64 bits copied down)
			__m128 lo = _mm_movelh_ps(min, min);
			_mm_storel_pi((__m64*)&bb0->min, lo); 
    		_mm_storel_pi((__m64*)&bb1->min, hi); 

			hi = _mm_movehl_ps(max, max);  // [Z, Y, Z, Y] (top 64 bits copied down)
			lo = _mm_movelh_ps(max, max);
			_mm_storel_pi((__m64*)&bb0->max, lo); 
    		_mm_storel_pi((__m64*)&bb1->max, hi); 
		}

		//do bounding test for left over triangle
		if (!divisible2)
		{
			float* v0 = (float*)((uint8_t*)dd->vertices + i * dd->vertexSize);
			float* v1 = (float*)((uint8_t*)dd->vertices + (i + 1) * dd->vertexSize);
			float* v2 = (float*)((uint8_t*)dd->vertices + (i + 2) * dd->vertexSize);

			srBoundingBox* bb0 = &dd->boundingBoxes[box++];

			bb0->min.x = SR_MIN3(v0[0], v1[0], v2[0]);
			bb0->min.y = SR_MIN3(v0[1], v1[1], v2[1]);

			bb0->max.x = SR_MAX3(v0[0], v1[0], v2[0]);
			bb0->max.y = SR_MAX3(v0[1], v1[1], v2[1]);

			dd->vertexCount += 3;
		}
			

/*
		uint32_t i = 0;
		for (; i < dd->vertexCount; i += 3)
		{
			float* v0 = (float*)((uint8_t*)dd->vertices + i * dd->vertexSize);
			float* v1 = (float*)((uint8_t*)dd->vertices + (i + 1) * dd->vertexSize);
			float* v2 = (float*)((uint8_t*)dd->vertices + (i + 2) * dd->vertexSize);

			srBoundingBox* bb0 = &dd->boundingBoxes[box++];

			bb0->min.x = SR_MIN3(v0[0], v1[0], v2[0]);
			bb0->min.y = SR_MIN3(v0[1], v1[1], v2[1]);

			bb0->max.x = SR_MAX3(v0[0], v1[0], v2[0]);
			bb0->max.y = SR_MAX3(v0[1], v1[1], v2[1]);
		}
			*/
	}
}

void RendererCreateThreads()
{
	threadCount = SDL_GetNumLogicalCPUCores();

	threads = (SDL_Thread**)malloc(threadCount * sizeof(SDL_Thread*));
	assert(threads != NULL);
	threadData = (ThreadData*)malloc(threadCount * sizeof(ThreadData));
	assert(threadData != NULL);

//	doneSemaphore = SDL_CreateSemaphore(0);
//	quitSemaphore = SDL_CreateSemaphore(0);

	for (uint32_t i = 0; i < threadCount; i++)
	{
		threadData[i].start = wnd.height / threadCount * i;
		threadData[i].end = wnd.height / threadCount * (i + 1);
		threadData[i].doneSemaphore = SDL_CreateSemaphore(0);
		threadData[i].workSemaphore = SDL_CreateSemaphore(0);
		threadData[i].displayBuffer = &displayBuffers[0];
		threads[i] = SDL_CreateThread(colorGradient, "thread", &threadData[i]);
		SDL_SignalSemaphore(threadData[i].workSemaphore);
	}

//	for (uint32_t i = 0; i < threadCount; i++)
		
}

void RendererCreate()
{
	srCreateBuffer(wnd.width, wnd.height, SR_FORMAT_R8G8B8A8, &displayBuffers[0]);
	srCreateBuffer(wnd.width, wnd.height, SR_FORMAT_R8G8B8A8, &displayBuffers[1]);
	
	RendererCreateThreads();
}

void RendererDestroy()
{
	for (uint32_t i = 0; i < threadCount; i++)
		SDL_WaitThread(threads[i], NULL);

	free(threadData);
	free(threads);

	srFreeBuffer(&displayBuffers[0]);
	srFreeBuffer(&displayBuffers[1]);
}

void RendererResize()
{
	
	SDL_GetWindowSize(wnd.handle, (int*)&wnd.width, (int*)&wnd.height);
	if (wnd.texture) SDL_DestroyTexture(wnd.texture);
	wnd.texture = SDL_CreateTexture(wnd.renderer, SDL_PIXELFORMAT_ARGB8888,	SDL_TEXTUREACCESS_STREAMING, wnd.width, wnd.height);
		
	for (uint32_t i = 0; i < threadCount; i++)
		SDL_WaitSemaphore(threadData[i].doneSemaphore);

	srResizeBuffer(wnd.width, wnd.height, &displayBuffers[0]);
	srResizeBuffer(wnd.width, wnd.height, &displayBuffers[1]);
}

void RendererPresent()
{
	
	SDL_UpdateTexture(wnd.texture, NULL, displayBuffers[currentBuffer].data, displayBuffers[currentBuffer].width * displayBuffers[currentBuffer].format);

//	SDL_RenderClear(wnd.renderer);
	SDL_RenderTexture(wnd.renderer, wnd.texture, NULL, NULL);
	SDL_RenderPresent(wnd.renderer);
	
/*
	void* Pixels;
	int Pitch;

	SDL_LockTexture(wnd.texture, NULL, &Pixels, &Pitch);
	memcpy(Pixels, displayBuffers[currentBuffer].data, Pitch * displayBuffers[currentBuffer].height);
	SDL_UnlockTexture(wnd.texture);

//	SDL_RenderClear(wnd.renderer);
	SDL_RenderTexture(wnd.renderer, wnd.texture, NULL, NULL);
	SDL_RenderPresent(wnd.renderer);
	*/
}

void RendererDraw()
{
	
	
	for (uint32_t i = 0; i < threadCount; i++)
		SDL_WaitSemaphore(threadData[i].doneSemaphore);

	

	for (uint32_t i = 0; i < threadCount; i++)
	{
		threadData[i].displayBuffer = &displayBuffers[currentBuffer == 1 ? 0 : 1];
		SDL_SignalSemaphore(threadData[i].workSemaphore);
	}

	RendererPresent();

	currentBuffer++;
	if (currentBuffer > 1)
		currentBuffer = 0;
}

//Fps
int Frame = 0;
int Final_Time;
int Init_Time = 0;
int Final_Fps = 0;
char CharFPS[64];

void CalcFps(const char* Title)
{
	Frame++;
	Final_Time = time(NULL);
	if (Final_Time - Init_Time > 0)
	{
		Final_Fps = Frame / (Final_Time - Init_Time);
		Frame = 0;
		Init_Time = Final_Time;

		sprintf(CharFPS, "%s fps: %d ms: %f", Title, Final_Fps, 1000.0 / Final_Fps);
		SDL_SetWindowTitle(wnd.handle, CharFPS);
	}
}

void RendererRun()
{
	
	while (appRun)
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_EVENT_WINDOW_RESIZED:
				RendererResize();
				break;

			case SDL_EVENT_QUIT:
			case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
				appRun = false;
				break;			

			default:
				break;
			}
		}

		RendererDraw();
		CalcFps("Raster ");
	}
}