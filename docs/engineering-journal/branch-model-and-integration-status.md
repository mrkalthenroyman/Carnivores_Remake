# Branch Model and Integration Status

**Document ID:** CRE-PROJECT-BRANCH-001  
**Version:** 0.4.0  
**Updated:** 2026-12-20  
**Status:** Active reference

## Canonical repository model

Carnivores Remake uses one Git repository and one canonical integration branch: main.

The canonical project tree is organized by ownership:

- engines/ — independently owned game engines.
- shared/ — cross-engine contracts and shared components.
- tools/ — project-wide authoring, conversion and diagnostic tools.
- tests/ — project-level integration and contract tests.
- docs/ — project-wide documentation and the Project Journal.

Each engine keeps its specification, engine-specific documentation, journal, source, interfaces and focused tests together under its own directory. There must not be a second permanent home for an engine elsewhere in the repository.

## Branch policy

- main is the authoritative project state and the only permanent integration branch.
- Focused branches may be created temporarily for bounded changes and reviewed through pull requests.
- Do not maintain long-lived branches as alternate homes for a particular engine's files or documentation.
- Integrate accepted work into main, verify the final tree, and retire temporary work branches when they are no longer needed.
- Do not force-push or discard history to make branches appear synchronized.
- Preserve commit ancestry when consolidating work so the original development history remains traceable.
- A project branch is not a separate project directory. The canonical path is determined by the repository tree on main.

## Audio Engine consolidation — 2026-12-20

Before consolidation, Audio Engine work existed across two branches:

- main contained an early Audio Engine specification (CRE-AUDIO-001 v0.1) and the newly created Project Journal.
- docs/audio-engine-foundation contained the expanded Audio Engine specification (CRE-AUDIO-001 v2.3.0), 22 supporting documents and a richer project overview.
- The branches had diverged from common ancestor 9c08b78c2e1e76f7525f098adaf59eca1ddb049b. The work branch had 179 commits not yet contained in main; main had 3 commits not present on the work branch at the time of comparison.
- Pull Request #1 was open and Draft, but GitHub reported merge conflicts (mergeable_state dirty).

The consolidation brings the work into one canonical directory:

- Audio Engine specification: engines/audio-engine/specification.md.
- Supporting documents: engines/audio-engine/docs/.
- Audio Engine journal: engines/audio-engine/journal/.
- Project-wide journal remains under docs/engineering-journal/.

The latest proposed specification (v2.3.0) is the canonical current document. The earlier v0.1 specification remains recoverable through the pre-consolidation main history; it is not kept as a second active specification file.

## Integration and preservation rules

1. Keep the newest accepted version of each canonical document in its owning directory.
2. Preserve superseded documents in Git history or an explicitly labeled archive only when there is a concrete need to keep a separately browsable file.
3. When moving files, update all relative links and search for references to old paths.
4. Preserve previous commits as ancestry when integrating independent branches.
5. Reconcile content changes in shared files instead of overwriting one branch's version.
6. After integration, inspect the entire resulting tree, verify expected document counts, scan internal links, and check that no old duplicate path remains.
7. Update the Project Journal with what was moved, what version became canonical, what history was preserved, and any limitations.

## Temporary branch retirement

A temporary branch should be retired only after its complete useful content and commit history are reachable from main, the pull request has been reconciled, and the main tree has been verified. A branch pointer that remains after integration must not be treated as a separate source of truth.

## Related records

- [Project Engineering Journal](README.md)
- [Project Journal](project/README.md)
- [Project entry — 2026-12-20](project/2026/12/2026-12-20.md)
- [Audio Engine directory](../../engines/audio-engine/README.md)
- [Audio Engine Journal](../../engines/audio-engine/journal/README.md)
- [Pull Request #1 — historical integration work](https://github.com/mrkalthenroyman/Carnivores_Remake/pull/1)


## Final integration verification — 2026-12-20

The consolidation was committed as:

- Commit: c29ac9f8e018511bd5ba81872176db809c955aab.
- First parent: 6a7a639be8d7f344f0e4c8f962caa99da65bb11c (main before integration).
- Second parent: baa4ab6e5268747839558941539acca7ecf5ea0f (Audio Engine work branch before integration).

GitHub recognized the PR as merged and closed. The docs/audio-engine-foundation branch reference was fast-forwarded to the same commit as main. A comparison returned identical histories, zero commits ahead and zero behind.

At the time of this integration check, the former branch reference still existed and pointed to the same commit as main. It was later deleted after a final branch audit. The current branch state is recorded below.


## Current branch state and organization closure — 2026-12-20

A fresh branch listing after retirement confirmed that **main is the only remaining branch** in the repository.

- `docs/audio-engine-foundation` has been deleted as a redundant branch reference.
- PR #1 remains closed and merged.
- Its integration commit, `c29ac9f8e018511bd5ba81872176db809c955aab`, remains in the ancestry of main and preserves the former work branch's commits.
- No separate permanent branch is maintained for Audio Engine or any other engine. Future focused branches are temporary and must be integrated back into main.

The repository organization audit also confirmed 44 Markdown files and 86 conventional inline relative Markdown links, with no unresolved local path targets. The check validated local path existence only; it did not validate external URLs or heading fragments.

**Result:** The one-repository / one-canonical-tree / one-permanent-branch organization goal is complete. Main remains the sole source of truth.

---

## Follow-up integration and temporary build branch — 2026-12-20

PR #2 and PR #3 are closed and merged into `main`. PR #3's merge commit is `374cce8b607323c34ae2d60f5e616768cb56aa4d`; the post-merge verification confirmed that `main` pointed to this commit.

The repository continues to have one permanent integration branch: `main`. A focused temporary branch named `build/audio-engine-cmake-foundation` was subsequently created from the PR #3 merge commit for BUILD-001. This is a task-scoped work branch, not a second permanent home for Audio Engine and not an alternate integration branch.

The branch is expected to be reviewed and integrated through a pull request after its scoped work and required evidence have been reconciled. It should be retired after integration, consistent with the branch policy above.
