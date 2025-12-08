import enquirer from "enquirer";
import { ConfigManager } from "./config/ConfigManager.js";
import { GameManager } from "./managers/GameManager.js";
import { SceneGenerator } from "./generators/SceneGenerator.js";
import { ComponentGenerator } from "./generators/ComponentGenerator.js";
import { SystemGenerator } from "./generators/SystemGenerator.js";
const { prompt } = enquirer;

export async function main(): Promise<void> {
  console.log("\n🎮 R-Type Generator CLI\n");

  // Initialize config manager
  const configManager = new ConfigManager();
  let config = await configManager.loadOrCreateConfig();

  // Initial lib selection if not set
  if (!config.libPath) {
    await configManager.selectLibFolder();
    config = await configManager.loadOrCreateConfig();
  }

  // Main menu loop
  let running = true;
  while (running) {
    const answers = await prompt<{
      mainAction: "add_game" | "options" | "exit" | string;
    }>([
      {
        type: "select",
        name: "mainAction",
        message: "Main Menu",
        choices: [
          ...config.games.map((game) => ({
            name: game.path,
            message: game.name,
          })),
          { name: "add_game", message: "➕ Add Game" },
          { name: "options", message: "⚙️  Options" },
          { name: "exit", message: "❌ Exit" },
        ],
      },
    ] as any);

    const mainAction = answers.mainAction;

    // Check if it's a game path
    const selectedGame = config.games.find((g) => g.path === mainAction);
    if (selectedGame) {
      await selectAndManageGame(configManager, selectedGame);
      config = await configManager.loadOrCreateConfig();
    } else if (mainAction === "add_game") {
      await addNewGame(configManager, config);
      config = await configManager.loadOrCreateConfig();
    } else if (mainAction === "options") {
      await configManager.selectLibFolder();
      config = await configManager.loadOrCreateConfig();
    } else if (mainAction === "exit") {
      running = false;
      console.log("\n👋 Goodbye!\n");
    }
  }
}

async function addNewGame(
  configManager: ConfigManager,
  config: any
): Promise<void> {
  const gameManager = new GameManager(configManager);
  try {
    await gameManager.registerGame();
  } catch (error: any) {
    console.error(`\n❌ Error: ${error.message}\n`);
  }
}

async function selectAndManageGame(
  configManager: ConfigManager,
  selectedGame: any
): Promise<void> {
  // Game submenu
  let managing = true;
  while (managing) {
    const answers = await prompt<{
      elementAction: "scene" | "component" | "system" | "back";
    }>([
      {
        type: "select",
        name: "elementAction",
        message: `Managing "${selectedGame.name}" - Select action:`,
        choices: [
          { name: "scene", message: "Add Scene" },
          { name: "component", message: "Add Component" },
          { name: "system", message: "Add System" },
          { name: "back", message: "Back to main menu" },
        ],
      },
    ] as any);

    const elementAction = answers.elementAction;

    switch (elementAction) {
      case "scene":
        try {
          const sceneGenerator = new SceneGenerator(
            configManager,
            selectedGame
          );
          await sceneGenerator.generate();
        } catch (error: any) {
          console.error(`\n❌ Error: ${error.message}\n`);
        }
        break;
      case "component":
        try {
          const componentGenerator = new ComponentGenerator(
            configManager,
            selectedGame
          );
          await componentGenerator.generate();
        } catch (error: any) {
          console.error(`\n❌ Error: ${error.message}\n`);
        }
        break;
      case "system":
        try {
          const systemGenerator = new SystemGenerator(
            configManager,
            selectedGame
          );
          await systemGenerator.generate();
        } catch (error: any) {
          console.error(`\n❌ Error: ${error.message}\n`);
        }
        break;
      case "back":
        managing = false;
        break;
    }
  }
}
