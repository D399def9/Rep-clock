# RepClock

A small SDL3 alarm clock written in C, built as a learning project. When the alarm goes off, you have to do **five push-ups** in front of the webcam to stop it — the camera feed is how the program checks that you actually did them.

## How it's supposed to work

1. The alarm triggers and starts beeping.
2. The webcam feed is shown in the window.
3. The program watches the feed for push-ups (body moving down and up).
4. Once five push-ups are counted, the alarm stops.

The camera pipeline below is the first building block: until the program can see you, it can't count push-ups.

## Requirements

- SDL 3.2.0 or newer (with camera support)
- A C compiler (`gcc`, `clang`, or MSVC)

## Build

```sh
cc main.c -o repclock $(sdl3-config --cflags --libs)
```

On Windows with MSVC, link against `SDL3.lib` and copy `SDL3.dll` next to the executable.

## Run

```sh
./repclock
```

## Status

The project is a work in progress. Current state of the camera pipeline:

- [x] Initialize SDL video, camera and audio subsystems
- [x] Create a window and renderer
- [x] Event loop with quit handling
- [x] Enumerate cameras with `SDL_GetCameras`
- [ ] Open the camera with `SDL_OpenCamera`
- [ ] Acquire frames with `SDL_AcquireCameraFrame`
- [ ] Upload frames to a streaming texture (`SDL_CreateTexture` + `SDL_UpdateTexture`)
- [ ] Draw the frame with `SDL_RenderTexture`
- [ ] Release frames with `SDL_ReleaseCameraFrame`
- [ ] Check camera permission state and handle denial
- [ ] Close the camera and free resources on exit
- [ ] Alarm sound and trigger time
- [ ] Push-up detection from the camera feed
- [ ] Stop the alarm after five push-ups

## How the camera pipeline works

1. **Enumerate** – `SDL_GetCameras(&count)` returns an array of camera IDs you own and must `SDL_free`.
2. **Open** – `SDL_OpenCamera(id, NULL)` opens the device with its default format.
3. **Acquire** – `SDL_AcquireCameraFrame(camera, NULL)` returns the newest frame or `NULL` if none is ready.
4. **Upload** – copy the frame pixels into an `SDL_Texture` created for the frame's size and format.
5. **Draw** – `SDL_RenderTexture` draws the texture each frame after `SDL_RenderClear`.
6. **Release** – `SDL_ReleaseCameraFrame` returns the frame to the camera; skipping it starves the buffer pool.
7. **Cleanup** – close the camera and destroy the texture, renderer and window before `SDL_Quit`.

## Progress log

**2026-12-30** – Set up the SDL3 "RepClock" project and got a window rendering a blue screen from a basic event loop. Added `SDL_Init` with camera support and `SDL_GetCameras`, fixed the pointer bug by passing `&count` and storing the returned `SDL_CameraID*`, and learned that enumerating cameras does not display anything. Studied the capture pipeline step by step: opening a camera with `SDL_OpenCamera`, acquiring frames with `SDL_AcquireCameraFrame`, uploading pixels to a streaming texture, drawing with `SDL_RenderTexture`, and releasing frames. Next: complete the loop and handle permissions and cleanup.
