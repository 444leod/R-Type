#!/bin/bash

# R-Type Generator - Global Installation Script
# This script installs the CLI tool globally for system-wide access

set -e

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
CLI_NAME="rtype-gen"

echo "🚀 Installing R-Type Generator CLI globally..."
echo ""

# Check if Node.js is installed
if ! command -v node &> /dev/null; then
    echo "❌ Node.js is not installed. Please install Node.js 18+ first."
    exit 1
fi

echo "✅ Node.js found: $(node --version)"
echo ""

# Navigate to the script directory
cd "$SCRIPT_DIR"

# Install dependencies
echo "📦 Installing dependencies..."
npm install

# Build the project
echo "🔨 Building TypeScript..."
npm run build

# Install globally
echo "🌍 Installing CLI globally..."
npm install -g .

echo ""
echo "✅ Installation complete!"
echo ""
echo "You can now use the CLI from anywhere:"
echo "  $ $CLI_NAME"
echo ""
echo "Configuration is stored in: ~/.rtype-generator/"
echo ""
echo "For more information, see USAGE.md"
