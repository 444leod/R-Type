import fs from "fs-extra";
import path from "path";
import { fileURLToPath } from "url";
import enquirer from "enquirer";
import { ConfigManager, GameConfig } from "../config/ConfigManager.js";
const { prompt } = enquirer;

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

export class ComponentGenerator {
  private configManager: ConfigManager;
  private game: GameConfig;

  constructor(configManager: ConfigManager, game: GameConfig) {
    this.configManager = configManager;
    this.game = game;
  }

  async generate(): Promise<void> {
    // Get component name
    const nameAnswer = await prompt<{ componentName: string }>([
      {
        type: "input",
        name: "componentName",
        message: "Enter component name:",
        validate: (value: string) => {
          if (!value) return "Component name is required";
          if (!/^[A-Z][a-zA-Z0-9]*$/.test(value))
            return "Component name must start with uppercase and contain only alphanumeric";
          return true;
        },
      },
    ] as any);

    const componentName = nameAnswer.componentName;

    // Create component
    await this._createComponent(componentName);
    console.log(`\n✅ Component "${componentName}" created successfully!\n`);
  }

  private async _createComponent(name: string): Promise<void> {
    const srcPath = path.join(this.game.path, "src");

    // Check if src exists
    if (!(await fs.pathExists(srcPath))) {
      throw new Error(`src/ folder does not exist at ${this.game.path}`);
    }

    // Create components folder if not exists
    const componentsPath = path.join(srcPath, "Components");
    await fs.ensureDir(componentsPath);

    // Create component file
    const componentPath = path.join(componentsPath, `${name}.hpp`);
    if (await fs.pathExists(componentPath)) {
      throw new Error(`Component file already exists at ${componentPath}`);
    }

    // Get template
    const templateDir = path.join(
      path.dirname(__dirname),
      "templates",
      "component"
    );

    // Read template
    const template = await fs.readFile(
      path.join(templateDir, "basic.hpp"),
      "utf-8"
    );

    // Replace placeholders
    const content = template
      .replace(/{{NAME}}/g, name)
      .replace(/{{UPPER_NAME}}/g, name.toUpperCase());

    // Write file
    await fs.writeFile(componentPath, content);
  }
}
