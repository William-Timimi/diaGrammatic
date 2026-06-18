Read @PRD.md and @progress.md.

Do exactly ONE small incomplete task from PRD.md.

Rules:
- Pick the next unchecked task.
- Inspect the relevant files before editing.
- Make the smallest useful change.
- Run relevant tests/checks if they exist.
- If the change works, commit it with a clear commit message.
- Update PRD.md by checking off the task only if it is actually complete.
- Append a short note to progress.md explaining:
  - what changed
  - what tests/checks were run
  - what remains

Completion protocol:
- If all PRD.md tasks are now complete, create or update .claude-runner/status.json with:

{
  "done": true,
  "reason": "All PRD tasks are complete."
}

- If tasks remain, create or update .claude-runner/status.json with:

{
  "done": false,
  "reason": "Tasks remain."
}

Important:
- Do not do more than one task.
- Do not start the next task.
- Do not make unrelated refactors.