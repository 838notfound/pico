#!/bin/sh
# Generate configure & friends for GIT users.

echo "Autoreconf..."
autoreconf --install --symlink --force
echo "Done."
