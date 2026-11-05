# Qt application template

This is a small project-native Qt application shell for bootstrapping another
application in this repository. It intentionally uses the existing
`sx_common` target for logging, generated version information, and shared theme
resources.

## Start a new application

1. Copy `apps/_template` to `apps/<new-app>`.
2. Rename `sx_app_template`, `app-template`, and the application identifiers in
   the copied files.
3. Add an `SX_BUILD_<APP>` option and `add_subdirectory(apps/<new-app>)` entry
   to the root `CMakeLists.txt`.
4. Replace or extend `AppHomeScreen` with the first application screen.

The template is not included by the root build while it remains under the
`_template` directory.
