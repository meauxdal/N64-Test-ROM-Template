## Building locally

Requires Docker.

```bash
chmod +x n64build.sh
./n64build.sh
```

Produces `n64_test.z64` in the project root.

## Building in CI

GitHub Actions workflow at `.github/workflows/build.yml`. libdragon is built
from a pinned commit and cached; update `LIBDRAGON_COMMIT` in the workflow
file deliberately when you want to move to a newer version.

## Using as a template

- Rename `PROG_NAME` in `Makefile`
- Replace the `menu_options` array and `run_test()` stub in `main.c`
- Add source files to `OBJS` in `Makefile` as needed
