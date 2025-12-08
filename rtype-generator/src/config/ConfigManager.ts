import fs from "fs-extra";
import path from "path";
import os from "os";
import enquirer from "enquirer";
const { prompt } = enquirer;

const CONFIG_DIR = path.join(os.homedir(), ".rtype-generator");
const CONFIG_FILE = path.join(CONFIG_DIR, ".rtype-generator-informations");

export interface GameConfig {
  name: string;
  path: string;
  folder: string;
  registeredAt: string;
}

export interface Config {
  libPath: string | null;
  games: GameConfig[];
}

export class ConfigManager {
  private config: Config | null = null;
  readonly configPath: string = CONFIG_FILE;

  async ensureConfigExists(): Promise<void> {
    await fs.ensureDir(CONFIG_DIR);

    if (await fs.pathExists(this.configPath)) {
      this.config = await fs.readJSON(this.configPath);
    } else {
      this.config = {
        libPath: null,
        games: [],
      };
      await this.saveConfig();
    }
  }

  async loadOrCreateConfig(): Promise<Config> {
    await this.ensureConfigExists();
    if (!this.config) throw new Error("Config not initialized");
    return this.config;
  }

  async saveConfig(): Promise<void> {
    if (!this.config) throw new Error("Config not initialized");
    await fs.writeJSON(this.configPath, this.config, { spaces: 2 });
  }

  async selectLibFolder(): Promise<string | null> {
    // If lib path already set, ask if user wants to change it
    if (this.config?.libPath) {
      const answers = await prompt<{ changePath: boolean }>([
        {
          type: "confirm",
          name: "changePath",
          message: `Current lib path: ${this.config.libPath}\nChange lib folder?`,
          initial: false,
        },
      ] as any);

      if (!answers.changePath) {
        return this.config.libPath;
      }
    }

    // Get parent directory to list available folders
    const parentDir = this.config?.libPath
      ? path.dirname(this.config.libPath)
      : process.cwd();
    const folders = await this._listValidFolders(parentDir);

    if (folders.length === 0) {
      console.log("❌ No valid folders found in current directory");
      return null;
    }

    const answer = await prompt<{ selectedFolder: string }>([
      {
        type: "select",
        name: "selectedFolder",
        message: "Select lib folder:",
        choices: folders.map((f) => ({
          name: f,
          message: f,
        })),
      },
    ] as any);

    const libPath = path.join(parentDir, answer.selectedFolder);

    // Verify it's a valid lib folder (contains subdirectories like ECS, Engine, etc.)
    const contents = await fs.readdir(libPath);
    if (contents.length === 0) {
      console.log("❌ Selected folder is empty");
      return await this.selectLibFolder();
    }

    if (!this.config) throw new Error("Config not initialized");
    this.config.libPath = libPath;
    await this.saveConfig();

    return libPath;
  }

  private async _listValidFolders(parentDir: string): Promise<string[]> {
    try {
      const entries = await fs.readdir(parentDir, { withFileTypes: true });
      return entries
        .filter((entry) => entry.isDirectory() && !entry.name.startsWith("."))
        .map((entry) => entry.name)
        .sort();
    } catch (error) {
      console.log("❌ Error reading directory:", (error as Error).message);
      return [];
    }
  }

  getLibPath(): string | null {
    return this.config?.libPath ?? null;
  }

  async addGame(game: GameConfig): Promise<void> {
    if (!this.config) throw new Error("Config not initialized");

    // Check if game already exists
    const exists = this.config.games.some((g) => g.path === game.path);
    if (exists) {
      throw new Error(`Game at ${game.path} is already registered`);
    }

    this.config.games.push(game);
    await this.saveConfig();
  }

  async removeGame(gamePath: string): Promise<void> {
    if (!this.config) throw new Error("Config not initialized");
    this.config.games = this.config.games.filter((g) => g.path !== gamePath);
    await this.saveConfig();
  }

  getGames(): GameConfig[] {
    return this.config?.games ?? [];
  }

  getGameByPath(gamePath: string): GameConfig | undefined {
    return this.config?.games.find((g) => g.path === gamePath);
  }
}
