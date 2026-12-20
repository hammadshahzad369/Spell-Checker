#!/bin/sh
# Compile src/main.cpp to WebAssembly for the browser version (web/).
# Needs Emscripten: https://emscripten.org/docs/getting_started/downloads.html
#   INVOKE_RUN=0      do not run main() on page load; the page calls it
#   EXIT_RUNTIME=0    keep the program loaded so it can check many documents
#   SINGLE_FILE=1     put the .wasm inside spellcheck.js, so index.html
#                     works when opened straight from the folder
#   --embed-file      pack data/dictionary.txt in as /dictionary.txt, the
#                     page's built-in dictionary (rebuild after changing it)
em++ -std=c++17 -O2 -Wall src/main.cpp -o web/spellcheck.js \
  -sINVOKE_RUN=0 -sEXIT_RUNTIME=0 -sALLOW_MEMORY_GROWTH=1 \
  -sENVIRONMENT=web -sSINGLE_FILE=1 \
  --embed-file data/dictionary.txt@/dictionary.txt \
  -sEXPORTED_RUNTIME_METHODS=callMain,FS
