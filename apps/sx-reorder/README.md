# SX Reorder

SX Reorder is the pane-oriented replacement for the legacy interactive Node
administration tool under `__SX__ReorderDocs`. Authentication and the read-only
server catalog use the API contract preserved in `__SX__WEBSITE_SERVICES`.
Import, draft, change, supplier, and activity records remain mock data.

## Architecture

```text
src/
  application/       Use-case coordination, navigation, and cross-page state
  domain/             UI-independent auth, catalog, import, draft, and sync types
  infrastructure/     Replaceable external-system gateways
  ui/app/             Composition root and top-level window
  ui/components/      Reusable pane, page, activity, and presentation components
  ui/views/           Workflow pages and authentication view
```

The main window is the composition root. It creates one `ApplicationState`, an
`ApplicationController`, and the active infrastructure gateways. Views receive
only the collaborators they need. They do not read credentials, call APIs, or
write files directly.

## Environments and local persistence

API environments are created at runtime from the sign-in view or Settings. The
environment name, Reorder root URL, Logify root URL, country code, selected
environment, and a generated device ID are stored in `sx-reorder.db` under the
platform application-data directory.

Passwords, Logify credentials, and Reorder bearer tokens are never written to
SQLite. Tokens live only in `ApiSession` and are cleared on sign-out.

## Authentication

`AuthenticationGateway` is the integration boundary. The network implementation
uses the website's two-step flow:

1. `POST {logifyRoot}/login` with email, password, and the persisted device ID.
2. `POST {reorderRoot}/api/users/login` with the returned Logify session and ID
   tokens.

The resulting Reorder bearer token is held in memory and used by the read-only
`GET {reorderRoot}/api/products` catalog request. Login is not automatically
retried because Logify applies failed-attempt lockouts.

## Server catalog

The catalog uses a sortable Qt model with global full-record search and exact
state, category, supplier, brand, product-group, batch-group, and country filters.
Thirty-eight columns cover identity, classification, supplier and producer data,
commercial and fractional-pallet prices, logistics, flags, and server metadata.
Visibility is controlled from the Columns menu and persisted in SQLite; headers
can also be moved and resized during the session.

Opening a product immediately shows the list record and then loads
`GET /api/products/getproductbyid/{id}` for the complete server object. The
read-only details route contains normalized overview sections and a recursive
tree with every field from the original API JSON. This preserves backend fields
that are not yet part of the normalized domain model.

## Workflow direction

The UI separates server truth from staged local work:

1. Import a supplier source into an isolated batch.
2. Parse and validate draft items locally.
3. Match drafts against the server catalog.
4. Build explicit create, update, conflict, or unchanged decisions.
5. Review and approve field-level changes.
6. Submit through a server gateway and record the operation result.

Controls that would mutate a server remain disabled until the real gateway,
review rules, and error/retry behavior are implemented.
