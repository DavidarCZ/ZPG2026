# Copilot Instructions

## Project Guidelines
- User prefers pragmatic/simple memory management for this project and considers full non-copyable/non-movable resource-wrapper strictness overkill.
- User prefers simple ownership semantics in this project: each DrawableObject should own and delete its own ShaderProgram/Transform/Model even if resources are duplicated.
- Use the Observer pattern in the project, ensuring that Camera and related systems maintain an observer-based design where appropriate.