*********** NB *********************
this repo is not ready for pull requests

# hammock

A terminal-based REST client built with `ncurses` and `libcurl`.

## Overview

For the interface layout, keyboard controls, and request-file behavior, see [Usage.md](Usage.md).

### Run

```sh
make hammock
./bin/hammock
```

## Build and run
0. Prequisites
Build tools: 
- autoconf
- automake
- libtool


1. install curl dev library with headers

```sh
apt-get install libcurl4-openssl-dev
```

2. install ncurses dev library with headers

```sh
apt-get install libncurses5-dev libncursesw5-dev
```
3. install jansson
https://jansson.readthedocs.io/en/latest/gettingstarted.html#compiling-and-installing-jansson
required version of 2.15.1


### Compile

```sh
git clone https://github.com/matinmazid/hammock.git
cd hammock
make
```


## Project Notes

- `src/gui.c` contains `main()` and the primary event loop.
- `src/scratch.c` is a toy program used for debugging and diagnostics.

## Licenses

This project is licensed under the MIT License. See [LICENSE](LICENSE).

Third-party software and license information are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
