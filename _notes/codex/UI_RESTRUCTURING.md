# UI Restructuring Plan

## Goal

Restructure the application around a clear multi-screen shell while preserving the current globe-based interface as a dedicated debug area.

## Planned changes

- Add a main menu/launcher as the application entry screen.
- Add a navigation shell, likely based on a central stacked screen container.
- Add a clean **Start** screen for the future normal application workflow.
- Add a **Templates / Examples** screen containing reusable UI patterns:
  - Empty workspace
  - Search and details
  - Globe/map workspace
  - Flight-plan builder
  - Dashboard
  - Settings/preferences
  - Windowed panel/component lab
  - Data presentation gallery
- Preserve the current globe, docks, renderer controls, search, flight-plan, and feature-detail UI as a separate **Debug** screen.
- Organize UI code by application shell, screens, reusable components, and styling rather than keeping all screens in one flat directory.
- Use the Windowed Panel template to demonstrate dockable, floating, tabbed, collapsible, and resizable panels, including tables, previews, inspectors, and layout persistence.
- Use the Data Presentation Gallery to compare tables, lists, cards, trees, key-value views, timelines, summaries, and map/globe presentations using the same sample data.
- Keep rendering, database, and domain code independent from the new navigation shell wherever possible.
- Build the new shell and example screens before moving or substantially changing the existing debug UI.
