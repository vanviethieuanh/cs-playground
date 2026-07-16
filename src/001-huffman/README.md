# Huffman Coding — 7 Levels

**Level 1 — The textbook Huffman**
In-memory ASCII string encoding. Count frequencies, build tree, generate codes, print bitstream. ~200–400 lines.

**Level 2 — Compress a file**
`./huffman input.txt output.huff`. Read files, write bits, store the tree. Introduces `BitWriter`.

**Level 3 — Decompression**
`./huffman -d output.huff restored.txt`. Two options for storing the tree: frequency table.

**Level 4 — Canonical Huffman**
Store only. Decoder reconstructs exact codes. Used by PNG, DEFLATE, JPEG.

**Level 5 — Streaming compressor**
Design an encoder API that processes chunks incrementally instead of loading everything into memory.

**Level 6 — Performance engineering**
Optimize: avoid recursion, multi-bit decode, lookup tables, SIMD, parallel frequency counting.

**Level 7 — Real-world Huffman**
Huffman as a component in larger pipelines: Deflate, Brotli, Zstd, JPEG, PNG.
