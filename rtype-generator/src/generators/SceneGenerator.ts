import fs from "fs-extra";
import path from "path";
import { fileURLToPath } from "url";
import enquirer from "enquirer";
import { ConfigManager, GameConfig } from "../config/ConfigManager.js";
const { prompt } = enquirer;

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

export class SceneGenerator {
  private configManager: ConfigManager;
  private game: GameConfig;

  constructor(configManager: ConfigManager, game: GameConfig) {
    this.configManager = configManager;
    this.game = game;
  }

  async generate(): Promise<void> {
    // Get scene name
    const nameAnswer = await prompt<{ sceneName: string }>([
      {
        type: "input",
        name: "sceneName",
        message: "Enter scene name:",
        validate: (value: string) => {
          if (!value) return "Scene name is required";
          if (!/^[A-Z][a-zA-Z0-9]*$/.test(value))
            return "Scene name must start with uppercase and contain only alphanumeric";
          return true;
        },
      },
    ] as any);

    const sceneName = nameAnswer.sceneName;

    // Get rendering option
    const renderingAnswer = await prompt<{ rendering: "sfml" | "none" }>([
      {
        type: "select",
        name: "rendering",
        message: "Select rendering option:",
        choices: [
          { name: "sfml", message: "SFML Rendering" },
          { name: "none", message: "No rendering (basic scene)" },
        ],
      },
    ] as any);

    const rendering = renderingAnswer.rendering;

    // Get networked option
    const networkedAnswer = await prompt<{ networked: boolean }>([
      {
        type: "confirm",
        name: "networked",
        message: "Add networking support?",
        initial: false,
      },
    ] as any);

    const isNetworked = networkedAnswer.networked;
    if (isNetworked) {
      console.log("\n⚠️  Networking support is not implemented yet\n");
    }

    // Create scene
    await this._createScene(sceneName, rendering);
    console.log(`\n✅ Scene "${sceneName}" created successfully!\n`);
  }

  private async _createScene(
    name: string,
    rendering: "sfml" | "none"
  ): Promise<void> {
    const srcPath = path.join(this.game.path, "src");

    // Check if src exists
    if (!(await fs.pathExists(srcPath))) {
      throw new Error(`src/ folder does not exist at ${this.game.path}`);
    }

    // Create scenes folder if not exists
    const scenesPath = path.join(srcPath, "scenes");
    await fs.ensureDir(scenesPath);

    // Create scene folder
    const scenePath = path.join(scenesPath, name);
    if (await fs.pathExists(scenePath)) {
      throw new Error(`Scene folder already exists at ${scenePath}`);
    }
    await fs.ensureDir(scenePath);

    // Get template
    const templateDir = path.join(
      path.dirname(__dirname),
      "templates",
      "scene"
    );
    const templateType = rendering === "sfml" ? "sfml" : "basic";

    // Read templates
    const hppTemplate = await fs.readFile(
      path.join(templateDir, `${templateType}.hpp`),
      "utf-8"
    );
    const cppTemplate = await fs.readFile(
      path.join(templateDir, `${templateType}.cpp`),
      "utf-8"
    );

    // Replace placeholders
    const hppContent = hppTemplate
      .replace(/{{NAME}}/g, name)
      .replace(/{{UPPER_NAME}}/g, name.toUpperCase());

    const cppContent = cppTemplate
      .replace(/{{NAME}}/g, name)
      .replace(/{{UPPER_NAME}}/g, name.toUpperCase());

    // Write files
    await fs.writeFile(path.join(scenePath, `${name}.hpp`), hppContent);
    await fs.writeFile(path.join(scenePath, `${name}.cpp`), cppContent);
  }
}
