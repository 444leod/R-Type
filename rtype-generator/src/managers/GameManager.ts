import fs from "fs-extra";
import path from "path";
import enquirer from "enquirer";
import { ConfigManager, GameConfig } from "../config/ConfigManager.js";
const { prompt } = enquirer;

export class GameManager {
  readonly configManager: ConfigManager;

  constructor(configManager: ConfigManager) {
    this.configManager = configManager;
  }

  listGames(): void {
    const games = this.configManager.getGames();

    if (games.length === 0) {
      console.log("\n📭 No games registered yet\n");
      return;
    }

    console.log("\n📋 Registered Games:\n");
    games.forEach((game, index) => {
      console.log(`${index + 1}. ${game.name}`);
      console.log(`   Path: ${game.path}`);
    });
    console.log();
  }

  async registerGame(): Promise<void> {
    console.log("\n🎮 Register New Game\n");

    const libPath = this.configManager.getLibPath();
    if (!libPath) {
      console.log("❌ Please set up lib folder first\n");
      return;
    }

    // Get parent directory of lib
    const projectRoot = path.dirname(libPath);

    // List available game folders (client, server, etc.)
    const folders = await this._listGameFolders(projectRoot);

    if (folders.length === 0) {
      console.log("❌ No valid game folders found\n");
      return;
    }

    const selectedFolderAnswer = await prompt<{ selectedFolder: string }>([
      {
        type: "select",
        name: "selectedFolder",
        message: "Select game folder:",
        choices: folders.map((f) => ({
          name: f,
          message: f,
        })),
      },
    ] as any);

    const gamePath = path.join(
      projectRoot,
      selectedFolderAnswer.selectedFolder
    );

    // Validate game structure
    const validation = await this._validateGameStructure(gamePath);
    if (!validation.valid) {
      console.log(
        `\n❌ Invalid game folder structure:\n${validation.errors.join("\n")}\n`
      );
      return;
    }

    // Get custom game name
    const gameNameAnswer = await prompt<{ gameName: string }>([
      {
        type: "input",
        name: "gameName",
        message: `Enter game name (default: ${selectedFolderAnswer.selectedFolder}):`,
        initial: selectedFolderAnswer.selectedFolder,
      },
    ] as any);

    const game: GameConfig = {
      name: gameNameAnswer.gameName,
      path: gamePath,
      folder: selectedFolderAnswer.selectedFolder,
      registeredAt: new Date().toISOString(),
    };

    try {
      await this.configManager.addGame(game);
      console.log(
        `\n✅ Game "${gameNameAnswer.gameName}" registered successfully!\n`
      );
    } catch (error) {
      console.log(`\n❌ ${(error as Error).message}\n`);
    }
  }

  async selectGame(): Promise<GameConfig | null> {
    const games = this.configManager.getGames();

    if (games.length === 0) {
      console.log("\n❌ No games registered. Please register a game first.\n");
      return null;
    }

    const selectedGameAnswer = await prompt<{ selectedGame: string }>([
      {
        type: "select",
        name: "selectedGame",
        message: "Select a game:",
        choices: games.map((g) => ({
          name: g.path,
          message: `${g.name} (${g.folder})`,
        })),
      },
    ] as any);

    return (
      games.find((g) => g.path === selectedGameAnswer.selectedGame) ?? null
    );
  }

  private async _listGameFolders(projectRoot: string): Promise<string[]> {
    try {
      const entries = await fs.readdir(projectRoot, { withFileTypes: true });
      return entries
        .filter((entry) => entry.isDirectory() && !entry.name.startsWith("."))
        .map((entry) => entry.name)
        .filter(
          (name) =>
            ![
              "build",
              "lib",
              "assets",
              "documentation",
              "profiles",
              "rtype_venv",
              "rtype-generator",
              "scripts",
              "shared",
              ".cache",
              ".git",
              ".github",
              ".vscode",
            ].includes(name)
        )
        .sort();
    } catch (error) {
      console.log(
        "❌ Error reading project directory:",
        (error as Error).message
      );
      return [];
    }
  }

  private async _validateGameStructure(
    gamePath: string
  ): Promise<{ valid: boolean; errors: string[] }> {
    const errors: string[] = [];

    // Check if CMakeLists.txt exists
    const cmakePath = path.join(gamePath, "CMakeLists.txt");
    if (!(await fs.pathExists(cmakePath))) {
      errors.push("Missing CMakeLists.txt");
    }

    // Check if src folder exists
    const srcPath = path.join(gamePath, "src");
    if (!(await fs.pathExists(srcPath))) {
      errors.push("Missing src/ folder");
    } else {
      // Check if main.cpp exists in src
      const mainCppPath = path.join(srcPath, "main.cpp");
      if (!(await fs.pathExists(mainCppPath))) {
        errors.push("Missing src/main.cpp");
      }
    }

    return {
      valid: errors.length === 0,
      errors,
    };
  }
}
