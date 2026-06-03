#!/bin/bash

# Divine Earthly Sovereign RAG Pipeline
# Binds local text files to the LLM to prevent hallucinations.

DOC=$1
QUERY=$2

if [ ! -f "$DOC" ]; then
    echo "[-] Error: Akashic record (document) not found!"
    exit 1
fi

# Extract text (must be kept brief to fit the 1GB / 512 token boundary)
CONTENT=$(cat "$DOC")

# Construct the Pramana-Nyaya strict logic prompt
PROMPT="System: You are an autonomous offline Sovereign Intelligence node. Answer the question STRICTLY using ONLY the provided Document text. If the answer is not in the text, say 'Insufficient data'.\n\nDocument:\n${CONTENT}\n\nQuestion:\n${QUERY}\n\nAnswer:"

echo "[+] Injecting local knowledge base into the execution graph..."

# Execute the edge engine with strict memory constraints
./build/bin/llama-cli -m sovereign-mini.gguf \
    -n 128 \
    -t 4 \
    -c 512 \
    -b 16 \
    --no-mmap \
    --color auto \
    -p "$PROMPT" --reverse-prompt ">"
