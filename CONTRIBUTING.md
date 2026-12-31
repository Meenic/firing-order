# Contributing

Thanks for wanting to help! This is a hobby project, so replies can take a while.

- **Found a bug?** Open an issue with your system, your terminal and the engine you
  were driving.
- **Have an idea?** Check the [roadmap](ROADMAP.md) first, then open an issue.
- **Fixing something small?** Send a pull request.
- **Adding an engine?** One per pull request, as one new file: copy a file in `engines/`
  and change the numbers. The file name is the engine's id and never changes, so pick a
  clear one with only `a-z`, `0-9`, dots and dashes (not only digits), like
  `nissan-350z.inc`. To hear it, run
  `./firing-order --render <id> engine.wav 45`. The pull request's `wavs` check makes the
  same WAV for us.
- **Planning something big?** Open an issue before you write the code.

Please keep the rest in `firing-order.cpp`, with no libraries and no audio samples. Run
`./firing-order --test` before you send a pull request.

By contributing, you agree that your work is shared under the [MIT licence](LICENSE).
