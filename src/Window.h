typedef struct
{
	int32_t width;
	int32_t height;
	SDL_Window* handle;
	SDL_Surface* surface;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
} WindowHandle;

WindowHandle wnd;

void WindowCreate()
{
	wnd.width = 1920;//1920;
	wnd.height = 1080;//1110;

	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS);
	SDL_CreateWindowAndRenderer("Rasterizer", wnd.width, wnd.height, SDL_WINDOW_RESIZABLE | SDL_WINDOW_INPUT_FOCUS, &wnd.handle, &wnd.renderer);
	wnd.surface = SDL_GetWindowSurface(wnd.handle);
	wnd.texture = SDL_CreateTexture(wnd.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, wnd.width, wnd.height);
	SDL_SetWindowMinimumSize(wnd.handle, 800, 540);
	SDL_GetWindowSize(wnd.handle, (int*)&wnd.width, (int*)&wnd.height);
	SDL_SetWindowPosition(wnd.handle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
#ifdef _WIN32
	SDL_PropertiesID Properties = SDL_GetWindowProperties(wnd.handle);
	if (!Properties)
		WaveHwnd = NULL;
	else
		WaveHwnd = (HWND)SDL_GetPointerProperty(Properties, SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#endif	
}

void WindowDestroy()
{
	SDL_DestroyWindow(wnd.handle);
	SDL_Quit();
}