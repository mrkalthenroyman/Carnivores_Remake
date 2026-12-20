# Branch Model and Integration Status

**Document ID:** CRE-PROJECT-BRANCH-001  
**Version:** 0.1.0  
**Created:** 2026-12-20  
**Status:** Active reference

## Purpose

This document explains why the repository has multiple branches, which branch is the project baseline, how focused work is reviewed, and how branch synchronization is handled.

A Git branch is a separate line of project history. It is not a second independent repository and it does not automatically receive commits made on another branch.

## Branch roles

### main — project baseline

- main is the repository's default branch.
- It is the shared baseline for the project.
- Project-wide journal structure and entries currently live here.
- Changes on main are not automatically copied into work branches.

### docs/audio-engine-foundation — Audio Engine documentation work

- This branch contains the expanded Audio Engine design and planning documentation.
- Its work is proposed for review through [Pull Request #1](https://github.com/mrkalthenroyman/Carnivores_Remake/pull/1).
- Its content is not part of the main baseline until the pull request is merged.
- It is expected to be synchronized with main before integration when required.

Other focused branches may be created for future engines or project-wide work. Their names should communicate their scope.

## Current snapshot — 2026-12-20

The following is a dated snapshot, not a permanent claim about branch state:

| Item | Observed value |
|---|---|
| main head | b2739e67738353fa224ab91cb7280afef0c97268 |
| Audio work branch head | baa4ab6e5268747839558941539acca7ecf5ea0f |
| Common ancestor | 9c08b78c2e1e76f7525f098adaf59eca1ddb049b |
| Compare result (main to work branch) | Diverged |
| Commits ahead on work branch | 179 |
| Commits behind main | 2 |
| Pull request | [PR #1](https://github.com/mrkalthenroyman/Carnivores_Remake/pull/1) |
| PR state | Open, Draft, unmerged |
| GitHub mergeability state | dirty / not mergeable at the time checked |

The two commits on main after the common ancestor establish the Engineering Journal structure and update the root README navigation.

At this snapshot, the Engineering Journal files exist on main but not yet on docs/audio-engine-foundation. This is expected branch behavior, not file loss.

The root README has also evolved independently: the work branch contains the fuller project and Audio Engine documentation overview, while main currently contains the shorter project introduction plus Engineering Journal navigation. GitHub reports PR #1 as dirty; the exact conflict paths should be inspected during conflict resolution. The README is an obvious reconciliation target because its contents differ between the two branches, but do not assume it is the only conflicting path.

## Rules for branch synchronization

1. **Do not assume automatic propagation.** A commit on main does not update a feature branch, and a commit on a feature branch does not update main.
2. **Keep the pull request as the review boundary.** Focused work remains proposed until its PR is reviewed and merged.
3. **Synchronize deliberately.** Before merging a long-lived branch, bring it up to date with the latest base branch using a reviewed merge or rebase workflow.
4. **Resolve content, not just Git markers.** When the same document changed on both branches, preserve the valid information from both histories. Reconcile the project description and journal links in the root README.
5. **Recheck after synchronization.** Inspect the PR file list and diff, ensure no unrelated content disappeared, and verify GitHub reports a mergeable state before requesting final review.
6. **Do not force-push to hide divergence.** Preserve branch history unless a deliberate history rewrite is necessary and explicitly approved.
7. **Do not copy branch-only files by guesswork.** Let the reviewed branch integration bring the journal files from main into the work branch; do not create competing duplicates manually.
8. **Do not merge an open Draft PR automatically.** Keep PR #1 as Draft until its architecture review and integration checks are complete and the repository owner explicitly requests merging.

## Recommended resolution sequence for PR #1

1. Review the exact merge-conflict paths reported by GitHub or resolve them in a local clone.
2. Preserve the detailed Audio Engine project overview from the work branch and the Engineering Journal navigation from main in one coherent root README.
3. Merge or rebase the latest main history into docs/audio-engine-foundation through a deliberate, reviewable operation.
4. Confirm the journal files are present on the work branch after synchronization.
5. Review the resulting PR diff to ensure the journal history is not misrepresented as new Audio Engine implementation work.
6. Recheck mergeability and keep the PR Draft until the user requests a different state.

## Historical note

The Engineering Journal was initially created on main on 2026-12-20. It was not backported into the Audio Engine work branch during the branch audit, because the branch already had independent documentation changes and PR #1 reported merge conflicts. The correct integration point is a deliberate branch synchronization and conflict-resolution step, not blind copying.

## Related records

- [Engineering Journal index](README.md)
- [Project Journal](project/README.md)
- [Project entry — 2026-12-20](project/2026/12/2026-12-20.md)
- [Audio Engine Journal](systems/audio-engine/README.md)
- [PR #1](https://github.com/mrkalthenroyman/Carnivores_Remake/pull/1)
