#!/bin/bash
# setup-opencode-sessions.sh
# Run this once to create dedicated sessions for each role, 
# then update .vscode/tasks.json with the session IDs

echo "=========================================="
echo "Creating OpenCode Sessions for Each Role"
echo "=========================================="
echo ""
echo "This will create 4 new sessions. A moment of patience..."
echo ""

# Create Build session
echo "Creating Build session..."
opencode --agent build --prompt "I am the Build agent. Ready to work." > /dev/null 2>&1 &
sleep 2

# Create Plan session
echo "Creating Plan session..."
opencode --agent plan --prompt "I am the Plan agent. Ready to work." > /dev/null 2>&1 &
sleep 2

# Create Review session
echo "Creating Review session..."
opencode --agent plan --prompt "I am the Review agent. Ready to work." > /dev/null 2>&1 &
sleep 2

# Create Tests session
echo "Creating Tests session..."
opencode --agent build --prompt "I am the Testing agent. Ready to work." > /dev/null 2>&1 &
sleep 2

# Wait for all background jobs
wait

echo ""
echo "=========================================="
echo "Sessions Created! Here are the IDs:"
echo "=========================================="
echo ""

# List the sessions with their IDs
opencode session list -n 4 --format json | jq -r '.[] | "\(.id) - \(.title)"'

echo ""
echo "=========================================="
echo "Next Steps:"
echo "=========================================="
echo ""
echo "1. Copy the 4 most recent session IDs above"
echo ""
echo "2. Edit .vscode/tasks.json and update the commands:"
echo "   - Build:  opencode -s ses_XXXX --agent build"
echo "   - Plan:   opencode -s ses_YYYY --agent plan"
echo "   - Review: opencode -s ses_ZZZZ --agent plan -m anthropic/claude-sonnet-5-5"
echo "   - Tests:  opencode -s ses_WWWW --agent build --prompt ..."
echo ""
echo "3. Reload VS Code (Ctrl+Shift+P → Reload Window)"
echo ""
echo "From then on, each terminal will resume its own session!"
