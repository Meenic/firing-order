# Working on Firing Order

A fun, MIT-licensed hobby project: engine sounds simulated live in C++, driven from
a terminal. Meenic owns it and decides what gets merged, and anyone can contribute.
No deadlines. When something gets complicated, cut it down.

Read [README.md](README.md) for what it does and how to build it, and
[ROADMAP.md](ROADMAP.md) for what comes next.

## Keep it simple

- The program is `firing-order.cpp`, split into 12 numbered sections. New code goes in
  the section it belongs to. Every engine is a file in `engines/`.
- No third-party libraries and no audio samples. That is the point of the project.
- It has to build and run on Windows, Linux and macOS.
- The dashboard fits in 80 x 24 and shows 15 engines per page. Engine names fit up to
  20 characters.
- Comments are short: the fact, not the story.

## How we work

Helping a contributor? Follow [CONTRIBUTING.md](CONTRIBUTING.md) instead of these
steps. The rest of this file still applies.

1. Take the first unchecked item in the roadmap, unless the owner picks another.
2. Give a short plan and wait for "go".
3. Work on a branch (`feat/`, `fix/`, `docs/`, `chore/`), one item per pull request.
4. Test it, reread the whole diff, and say what was not tested.
5. The owner reviews. Ask before committing, pushing or merging.
6. Tick the item in the roadmap in the same pull request.

New ideas go on the roadmap, not into the current branch. Bugs go in GitHub Issues.

Commits and pull request titles look like `feat: add fart engine and g-meter`:
a type, then a short summary in lower case.

## Testing

Always:

- It builds without warnings. The commands are in the README; add `-Wall -Wextra`.
- `./firing-order --test` passes for every engine.

When the sound code changes:

- Engines that were not meant to change must sound exactly the same. Build `main`
  and the branch on one computer with one compiler, run `--render <id> out.wav 6`
  with both, and compare the files byte for byte.
- AI tools can't hear. Measure what you can, then give a person a WAV to listen to.
  The owner has the final say on the sound.

When the dashboard or keys change, run it live and check that it still fits in
80 x 24.

## Adding an engine

- Add one file to `engines/`. Nothing else needs a change: the build finds it, and the
  README only names a few examples.
- The file name is the engine's id: `a-z`, `0-9`, dots and dashes, not only
  digits. It never changes after a release, even if the engine gets a new name.
- New engines come last, sorted by id. The owner sorts them into `order` in
  `makeEngines()` before a release: favourites on page 1, then cars, bikes and the rest.
  This changes engine numbers, but not ids.

## Other people's pull requests

- Read the code before building or running it, and before approving its checks.
- For a new engine, the owner listens to a WAV before merging. The `wavs` check makes
  one, and before and after for changed engines: open its run and see the summary.
- A big rewrite starts as an issue, not a pull request.

## Releasing

Pushing a `v` tag publishes a release straight away, so only the owner does it.

1. Add the new engines to `order` in `makeEngines()`.
2. Change the version in `CMakeLists.txt` and in `--version` in `firing-order.cpp`.
3. Merge, and wait for the builds on `main` to pass.
4. Tag that commit `vX.Y.Z` and push the tag.
5. Add a sentence or two about what is new above the "Full Changelog" link. Editing
   the notes replaces all of the text, so keep the link.

The release also gets `firing-order.cpp` as one file, made by `single-file.cmake`.

The demo video in the README is a GitHub upload, not a file in the repository.
