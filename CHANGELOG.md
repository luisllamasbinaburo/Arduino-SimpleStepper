# Changelog

## 1.0.1

- Initialize the sequence index for deterministic behavior in local and dynamically created objects.
- Share immutable phase tables so copied and assigned instances do not retain pointers into a destroyed source object.
- Preserve the public API, phase tables, and first-step behavior of existing global objects.
- Add beginner and non-blocking timing examples, native sequence tests, and multi-board CI.
- Add a real-library sequence simulator, wiring diagram, PlatformIO metadata, and English documentation.
