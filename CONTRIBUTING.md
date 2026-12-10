# How to contribute

This project is open to contributions from volunteers. Bug reports are also welcome.

## Good first issues

 * Writing guides/how to use articles on various DGM modules
 * Support of other compilers / IDEs
 * Adding unit tests
 * Adding examples for something I might've missed
 * Improvements to CMake / CI

## Pull Requests

 * I (Jakub Neruda) am the only maintainer, so only my approve is required
 * If you are not sure about a change, you can find me on [Mastodon](https://techhub.social/@jakub_neruda), [LinkedIn](https://www.linkedin.com/in/jakub-neruda/), or possibly on SFML Discord. Feel free to PM me for help / consultation.
 * PR checks need to pass. Integration tests have tendencies to fail due to rate limits on 3rd party APIs. Reruns usually help.

## Style conventions

The repository has a `.clang-format` set up. If you are working in MSVC, you can apply it with Ctrl+K,F or even better, install some Format on Save extension that will do it for you. If you use VS Code and know how to set it up, PR with a guide added under [docs](docs) is welcome.

Other conventions:
 * Class is either pure-virtual (aka interface class), or `final` - in other words, do not share logic via base classes, use composition instead.
    * Optional: [pure-virtual methods are never virtual](https://medium.com/@nerudaj/tuesday-coding-tip-57-no-public-virtual-methods-044033144f3d)
 * No member attribute prefixes
 * No free-standing methods in `dgm` namespace - use classes with `static` methods instead
 * No free-standing .cpp local methods in anonymouse namespace - use `static` methods instead
