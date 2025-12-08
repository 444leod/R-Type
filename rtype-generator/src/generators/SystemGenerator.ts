import fs from "fs-extra";
import path from "path";
import { fileURLToPath } from "url";
import enquirer from "enquirer";
import { ConfigManager, GameConfig } from "../config/ConfigManager.js";
const { prompt } = enquirer;

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

export class SystemGenerator {
  private configManager: ConfigManager;
  private game: GameConfig;

  constructor(configManager: ConfigManager, game: GameConfig) {
    this.configManager = configManager;
    this.game = game;
  }

  async generate(): Promise<void> {
    // Get system name
    const nameAnswer = await prompt<{ systemName: string }>([
      {
        type: "input",
        name: "systemName",
        message: "Enter system name:",
        validate: (value: string) => {
          if (!value) return "System name is required";
          if (!/^[A-Z][a-zA-Z0-9]*$/.test(value))
            return "System name must start with uppercase and contain only alphanumeric";
          return true;
        },
      },
    ] as any);

    const systemName = nameAnswer.systemName;

    // Get system type
    const typeAnswer = await prompt<{
      systemType: "update" | "render" | "event";
    }>([
      {
        type: "select",
        name: "systemType",
        message: "Select system type:",
        choices: [
          { name: "update", message: "Update System" },
          { name: "render", message: "Render System" },
          { name: "event", message: "Event System" },
        ],
      },
    ] as any);

    const systemType = typeAnswer.systemType;

    let template = "update";
    if (systemType === "render") {
      const renderAnswer = await prompt<{ renderer: "sfml" }>([
        {
          type: "select",
          name: "renderer",
          message: "Select renderer:",
          choices: [{ name: "sfml", message: "SFML" }],
        },
      ] as any);
      template = renderAnswer.renderer;
    } else if (systemType === "event") {
      const eventAnswer = await prompt<{ eventType: "sfml" }>([
        {
          type: "select",
          name: "eventType",
          message: "Select event type:",
          choices: [{ name: "sfml", message: "SFML Events" }],
        },
      ] as any);
      template = eventAnswer.eventType;
    }

    // Create system
    await this._createSystem(systemName, template);
    console.log(`\n✅ System "${systemName}" created successfully!\n`);
  }

  private async _createSystem(name: string, template: string): Promise<void> {
    const srcPath = path.join(this.game.path, "src");

    // Check if src exists
    if (!(await fs.pathExists(srcPath))) {
      throw new Error(`src/ folder does not exist at ${this.game.path}`);
    }

    // Create systems folder if not exists
    const systemsPath = path.join(srcPath, "Systems");
    await fs.ensureDir(systemsPath);

    // Create system file
    const systemPath = path.join(systemsPath, `${name}.hpp`);
    if (await fs.pathExists(systemPath)) {
      throw new Error(`System file already exists at ${systemPath}`);
    }

    // Get template
    const templateDir = path.join(
      path.dirname(__dirname),
      "templates",
      "system"
    );

    // Map template name
    let templateFile = "update.hpp";
    if (template === "render" || template === "sfml") {
      templateFile = "render.hpp";
    } else if (template === "event") {
      templateFile = "event.hpp";
    }

    // Read template
    const templateContent = await fs.readFile(
      path.join(templateDir, templateFile),
      "utf-8"
    );

    // Replace placeholders
    const content = templateContent
      .replace(/{{NAME}}/g, name)
      .replace(/{{UPPER_NAME}}/g, name.toUpperCase());

    // Write file
    await fs.writeFile(systemPath, content);
  }
}
