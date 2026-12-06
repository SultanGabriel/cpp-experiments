# MSFS24 SimVar catalog

The initial catalog is a code-defined list of official generic SimVar
descriptors for read-only diagnostics. Each descriptor carries its group path,
display label, exact SimVar name, raw unit, data type, and provenance. The
connection layer owns SimConnect registration, values, and status; UI code only
renders the resulting value records.

The first profile covers generic piston-engine and airframe health signals. A
missing or failed variable is reported as `Unavailable`, `Request failed`, or
`Stale`; it never implies that the aircraft is damaged. Direct simulator damage
signals remain distinct from operational condition evidence.

Aircraft-specific LVars and HVars are deliberately outside this catalog. If
added later, they must be separate versioned profiles with provenance marked
`Official`, `Observed`, or `Community`. This module does not enumerate
installed aircraft or parse external catalog files.
