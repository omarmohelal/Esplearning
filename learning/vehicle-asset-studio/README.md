# Visual Asset Studio

A standalone learning project for presenting static PNG assets in an ordinary static artwork catalog. It does not connect to the native application, any game, another process, or live scene telemetry.

## Open
From the repository root, open `learning/vehicle-asset-studio/index.html` in a modern browser. Keep the repository folder structure intact so relative image paths resolve.

## What to learn
1. Asset identity: use an explicit filename from a fixed catalog, not an invented identifier. The filename is split into a display name and variant suffix for this demo only.
2. Image loading: the browser decodes the PNG and preserves its transparency. The preview reports native dimensions on load and an error when the image is unavailable.
3. Composition: CSS object-fit: contain preserves aspect ratio, while a separate card supplies spacing, typography and contrast.
4. Reuse: icon-only, compact and detailed catalog styles share the same underlying image. The controls change presentation, not asset identity.
5. Testing: select the Spark variant 8, test light/dark/checkerboard backgrounds, change size, search and reset. Confirm that missing images report an error, narrow windows remain usable and the image is not stretched.

The catalog lists 539 PNG filenames verified in the source tree of base commit 04d1b99: 59 vehicles, 110 weapon artwork files, and 370 UI artwork files. Categories are based on filename prefixes, not inferred game metadata. Use the category selector and search to browse the collection. The source files are reused without copying or modifying them. Verify asset licensing before distributing externally.

Validation performed: inventory count, expected sample filename and JavaScript syntax parsing. The category filter and updated presentation still require browser QA. Browser interaction and visual QA have not been run. No native or production code was changed.
