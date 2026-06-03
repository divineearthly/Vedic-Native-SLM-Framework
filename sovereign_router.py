import argparse
import subprocess
import os

# Map repositories to their specific offline databases
REPO_MAP = {
    "krishi": "akashic_records/krishi_veda.txt",
    "water": "akashic_records/water_guardian_silchar.txt",
    "vedic": "akashic_records/vedic_sutra_architecture.txt",
    "karate": "akashic_records/martial_arts_media.txt"
}

def dispatch_query(repo, prompt):
    if repo not in REPO_MAP:
        print(f"[-] Error: Unrecognized repository '{repo}'.")
        return

    akashic_file = REPO_MAP[repo]
    
    if not os.path.exists(akashic_file):
        print(f"[-] Error: Knowledge base missing for {repo}.")
        return

    print(f"[▀] Routing query through {repo.upper()} node...")
    
    # The proven Kavach RAG wrapper from your earlier tests
    result = subprocess.run(
        ["./kavach_rag.sh", akashic_file, prompt], 
        capture_output=True, 
        text=True
    )
    
    output = result.stdout
    if '>' in output:
        response = output.split('>')[-2].strip()
        print(f"\n[ SYSTEM RESPONSE ]\n{response}\n")
    else:
        print("[-] Engine parsing fault.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Divine Earthly Sovereign Router")
    parser.add_argument("--repo", required=True, help="Target repository (krishi, water, vedic, karate)")
    parser.add_argument("--prompt", required=True, help="The query or data to process")
    
    args = parser.parse_args()
    dispatch_query(args.repo, args.prompt)
