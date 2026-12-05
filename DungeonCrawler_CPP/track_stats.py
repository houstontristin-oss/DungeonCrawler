import json
import os

stats_file = "/Users/tremor/CLionProjects/M3OEP-thousto2/player_stats.json"

# Check if the file exists, otherwise create an empty stats dictionary
if not os.path.exists(stats_file):
    stats = {"num_runs": 0, "total_gold": 0, "total_goblins": 0}
else:
    try:
        with open(stats_file, "r") as file:
            stats = json.load(file)

        # Ensure stats is a dictionary, not an integer or other unexpected type
        if not isinstance(stats, dict):
            stats = {"num_runs": 0, "total_gold": 0, "total_goblins": 0}

    except json.JSONDecodeError:
        # Handle corrupt JSON files
        print("Error: JSON file is corrupt. Resetting stats.")
        stats = {"num_runs": 0, "total_gold": 0, "total_goblins": 0}

print(f"Total Runs: {stats['num_runs']}, Total Gold: {stats['total_gold']}, Total Goblins: {stats['total_goblins']}")
