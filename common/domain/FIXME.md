# FIXME: Revisit domain ownership

The types in this directory are currently treated as shared code, but they are
closer to the SX World Sphere world model than to a generally reusable common
library.

Move this domain model into an application-specific or dedicated project
domain module once the application boundaries are clearer. Keep `common/`
focused on genuinely reusable infrastructure such as database helpers,
logging, themes, and UI components.
