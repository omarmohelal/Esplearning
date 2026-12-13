# Native Drawing Lab

A real C++/Win32 desktop image-composition lesson, separate from the existing application's runtime. Uses an existing repository PNG as a static visual asset. No HTML, external-process attachment, or game connection.

## Build and run

Open an x64 Native Tools Command Prompt for Visual Studio with the Windows SDK, from the repository root:

```bat
cd learning\native-drawing-lab
cl /nologo /std:c++17 /EHsc /W4 main.cpp /Fe:DrawingLab.exe user32.lib
DrawingLab.exe
```

To try a different authorized PNG, pass its quoted path to DrawingLab.exe. Press minus/plus to decrease/increase image size, B to change the preview background, R to reset. Resize the window to see the aspect-preserving layout.

## Learning path in main.cpp

- init(): create Direct2D and DirectWrite factories, decode the PNG with WIC and convert to premultiplied BGRA for transparency.
- prepare(): create device-dependent graphics resources once, instead of decoding the image for every paint.
- image(): fit the bitmap to a rectangle without stretching it; center the resulting image.
- text() and card(): separate text, layout and decoration from image drawing.
- paint(): compose a native preview surface, card, image, and asset metadata.
- windowProc(): handle resize, keyboard interaction and painting.
- discard(): release device-dependent resources and allow recovery from device recreation.

## Verification checklist

Compile using the command above. Confirm the original PNG appears, change backgrounds, resize, adjust the scale, reset, and pass a nonexistent filename to verify the error presentation. Confirm closing the window terminates the application.

Base: 04d1b99. The default PNG path was verified in the repository in the previous asset inspection. Windows compilation and interactive tests have not been performed in this environment. Existing native application sources and settings remain unchanged. Verify asset rights before redistribution.
