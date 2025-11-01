#!/bin/bash

# Navigate to the script's directory to ensure relative paths work
cd "$(dirname "$0")"

# Run premake5 to generate VSCode projects
vendor/bins/premake/MacOS/premake5 gmake2

# Pause the script to see output
echo
read -p "Process finished. Press Enter to exit."