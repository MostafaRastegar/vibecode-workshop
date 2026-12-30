---
name: api-endpoint-pattern
description: Use when creating or modifying REST API endpoints. Covers route naming, HTTP status codes, input validation, and error handling. Applies to any Python web framework project.
---

## Context

This project follows a contract-first development workflow. All API changes must have
a corresponding contract file before implementation.

## Route conventions

- Resource routes use plural nouns: `/resources` (not `/getResources`)
- Path parameters use `{resource_id}` format
- Use standard HTTP methods: GET (read), POST (create), PUT (replace), PATCH (partial update), DELETE (remove)
- Nest related resources: `/parent/{id}/children`

## Status codes (do not deviate)

- GET success → 200
- POST success → 201
- DELETE success → 204
- Validation failure → 422 (framework handles automatically)
- Missing resource → 404 with `HTTPException(status_code=404, detail="<resource> not found")`

## Input validation

- Every request body must have a Pydantic model (or equivalent schema)
- Required string fields: `min_length=1`
- Do NOT manually catch validation errors; let the framework return 422.

## Testing requirement

- Every endpoint must have a corresponding test using the project's test client
- Test at least: success path + 404 path (for get/update/delete) + validation error path
- Run `pytest` before marking complete.

## Project-specific details

See `references/project-context.md` for this project's resource names, field definitions,
and storage mechanism. Load that file when implementing.
