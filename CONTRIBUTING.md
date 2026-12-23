# Contributing to Games
Thanks for taking the time to contribute! If you're learning C++ and want to work on a game, you're welcome here. You don't need to understand the entire codebase to pick up an issue, however I do expect you to understand the code you submit.

If you're stuck, tell me what you tried and where you got confused. I'll be more than happy to walk you through the logic. All in-depth technical discussions will happen on my personal discord server.
Discord server invite link - https://discord.gg/XY6kS2FAk

## Table of Contents
- Getting Started
- AI usage policy
- How to Contribute
- Commit and Branch Naming Convention
- Coding Standards
- Adding a New Game
- Testing
- Pull Request Process
- Reporting Issues

## Getting Started
Check the open issues before starting work. If you find something you'd like to work on, leave a comment explaining how you plan to approach it. **Wait for me to assign the issue** to you before you start. This saves two people from spending their weekend fixing the same bug.
If you have an idea of your own, open an issue so we can discuss it first. You can ask technical questions directly on the issue.

**Windows and Linux contributors**,
You can contribute from either platform. Windows users can work directly in Command Prompt. Keep both platforms in mind when changing file paths, terminal behaviour or input handling. If you can only test on one, mention that in your pull request.

## AI usage policy
I'm fine with you using AI. You do the thinking. Let AI help with the typing.

for eg - If you change collision detection in Snake, I might ask what happens when the head moves into the cell the tail is about to leave. Can you explain why your code allows or rejects that move? What changes if the snake is growing?
Those are the kinds of questions you should be able to answer about your own work. If you can't explain what your code does, why it's needed and how you tested it, I won't merge the PR.

## How to Contribute
- Fix a bug in game logic, input handling or rendering.
- Improve an existing game or propose a new one.
- Refactor code that's difficult to follow or maintain.
- Add tests or document a sequence of moves that reproduces a bug.
- Improve documentation or fix platform-specific issues.
Note: Keep each contribution focused. If you spot an unrelated problem while working on an issue, open a separate issue for it.

## Branch Names and Commit Messages

### Branch Naming Convention

Use lowercase letters and hyphens between words.

| Type | Format | Example |
| --- | --- | --- |
| Feature | `feature/<short-description>` | `feature/snake-pause` |
| Bug fix | `fix/<short-description>` | `fix/connect-four-full-column` |
| Refactoring | `refactor/<short-description>` | `refactor/board-validation` |
| Testing | `test/<short-description>` | `test/diagonal-wins` |
| Documentation | `docs/<short-description>` | `docs/snake-controls` |

### Commit Naming Convention

Use clear and concise commit messages in the following format:

- `feat: Add pause functionality to Snake`
- `fix: Prevent invalid moves from consuming a turn in Connect Four`
- `refactor: Separate collision detection from rendering`
- `test: Cover diagonal win conditions in Connect Four`
- `docs: Document keyboard controls for Tetris`

> [!IMPORTANT]
> Avoid vague commit messages like `fix stuff`, `updated code` or `changes`.
> I should be able to understand what you changed just by looking at the commit history.
## Coding Standards
- Use C++17 and follow the style of the files you're editing.
- Give each game its own namespace. Several games define classes like Board, Player and Ground. Avoid using namespace directives in headers.
- Keep class declarations in .hpp files and implementations in .cpp files.
- Keep game rules independent of rendering. 
- Give each class a clear responsibility. For example, a tetromino can calculate its rotated coordinates, the ground can check whether they fit, and the game can decide whether to accept the rotation.
- Mark member functions const when they only read object state. Prefer standard containers and automatic resource management over manual allocation.
- Reuse the input validation helpers in utils/ for terminal prompts. Keep game-specific controls inside the game.
- Write #include paths from the project root, e.g. "utils/vec2.hpp". Files in the same directory can be included by name.
- Match the exact case of filenames in #include directives. A mismatch can go unnoticed on Windows and break compilation on Linux.

## Adding a New Game
1. Discuss the rules first. Open an issue describing the objective, controls, end conditions and what you plan to include in the first version.
2. Create a directory under BoardGames/ or ArcadeGames/. Keep the game's classes and assets together.
3. Provide a single entry point for the launcher. When the player quits, release any resources the game owns and return to the main menu.
4. Register the source files. Add the new .cpp files to add_executable in CMakeLists.txt.
5. Update main.cpp. Include the game header, add the menu option, update the upper bound passed to safeInputInt and add the corresponding switch case. Keep -1 available to exit.
6. Document the controls in the README. If you include third-party assets, credit the creator and include the applicable licence.

## Pull Request Process
1. Fork the repository and create a branch from the latest main once the issue is assigned to you.
2. Make your changes and test them. Review your diff for unrelated edits, executables, downloaded raylib files and editor settings.
3. Open a pull request with a specific title. Link the issue using Closes #issue-number.
4. Explain what changed, why you chose that approach and how you verified it. Include the platform you tested on and screenshots or a short recording for visual changes.
5. Push review fixes to the same branch so the discussion stays in one place.

NOTE: I only merge PRs from contributors assigned to the corresponding issue. If you can no longer work on an issue, leave a comment so I can make it available to someone else.

## Reporting Issues
Open an issue with a title that identifies the game and the problem. For example, Connect Four skips a player's turn after they select a full column.

For a bug, include the following details.
- Your operating system and compiler version, if relevant.
- The exact moves or key presses needed to reproduce the problem.
- What you expected and what happened instead.
- Any relevant error output, screenshots or recordings.
