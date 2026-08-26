# Repository Guidelines

## Project Structure & Module Organization

This repository provides GTK4 bindings as a Tya native package. Public Tya wrapper classes live in `src/gtk4/`, with one widget or API concept per file, such as `Button.tya` or `Application.tya`. Native C glue is in `native/gtk4_binding.c`, with exported declarations in `include/gtk4_binding.h`. Package metadata and native function registration are defined in `tya.toml`, and dependency lock state is in `tya.lock`. Examples are in `examples/`; shared sample assets are under `examples/assets/` and `assets/`. Tests live in `tests/`, with fixture consumers under `tests/fixtures/`.

## Build, Test, and Development Commands

- `pkg-config --exists gtk4`: verifies GTK4 development files are available.
- `tya install`: installs package dependencies from `tya.toml` and `tya.lock`.
- `tya doctor native`: checks native package configuration and toolchain readiness.
- `tya test`: runs the Tya test suite, including `tests/gtk4_test.tya`.
- `tya run examples/hello.tya`: runs the minimal GTK4 application example.
- `tya run examples/settings_panel.tya`: runs a broader widget demo.

Run commands from the repository root.

## Coding Style & Naming Conventions

Keep Tya wrapper files small and aligned with GTK4 concepts. Use class names in `PascalCase` and method names in `snake_case`, matching the existing files. Native exported C functions use the `tya_gtk4_*` prefix, and their Tya registrations use `gtk4_*_native` names in `tya.toml`. Keep edits surgical: update the Tya wrapper, C binding, header, and native function registration together when adding a native-backed API.

## Testing Guidelines

Tests use Tya's `unittest` framework. Add test methods to `tests/gtk4_test.tya` with names beginning `test_`. Prefer compile-safe and property-level assertions for widgets so tests remain suitable for automated environments. After changing bindings, run `tya doctor native` and `tya test`; run relevant examples when behavior depends on an actual GTK window.

## Commit & Pull Request Guidelines

The current history uses concise, imperative commit messages, for example `Add GTK4 native package`. Follow that style and keep each commit focused. Pull requests should include a short description, the commands run, and any GTK runtime caveats. Link related issues when available. Include screenshots or short recordings for visible UI changes, especially new widgets or example updates.

## Security & Configuration Tips

Do not commit machine-specific GTK paths or generated local build artifacts. Prefer `pkg-config`-discoverable settings through `tya.toml` over hardcoded include or linker paths.
