# lsystem_simple

A MayaFlux multimedia DSP project.

## Troubleshooting

If setup or a build fails, run `./validate.sh` from this project folder to check the installed MayaFlux package, its dependencies, and project files. Copy its report when requesting help.

## Reporting a problem

Build the project, then run `./run-report.sh`. It runs the project with MayaFlux's report configuration. Reproduce the problem, then close the application. Attach `mayaflux_run.txt` and `data/log/mayaflux_report.log` to the issue, together with the output of `./validate.sh`.

## Building

```bash
cmake --preset release
cmake --build --preset release --parallel
```
