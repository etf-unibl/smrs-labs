# SMRS Labs 2026/27

Laboratory exercises for **Specialized Microcomputer Systems (II cycle)**,
Faculty of Electrical Engineering, University of Banja Luka.

All labs run in one **dev container**, so every student and the instructor use the same
toolchain: GCC, arm-none-eabi-gcc, CMake/Ninja, QEMU and GDB, plus test and analysis tools
used later in the course. New labs are released during the semester (see *New labs* below).

## Quick start

1. Install Docker and VS Code with the *Dev Containers* extension (or use GitHub Codespaces).
2. Post your GitHub username in Google Classroom. The instructor creates your own **private**
   repository `etf-unibl/smrs-labs-<your-github-name>` from this one and GitHub e-mails you an
   invitation – accept it within 7 days.
3. Clone your repository, open it in VS Code and choose *Reopen in Container*. The first start
   downloads the course image (a few minutes).
   Cloning with **SSH** (`git@github.com:...`) is recommended. The container uses the SSH key of your
   computer, so load it into the ssh-agent once; on Windows, in PowerShell as administrator:
   `Get-Service ssh-agent | Set-Service -StartupType Automatic; Start-Service ssh-agent; ssh-add`
   (on Linux/macOS: `ssh-add`). Cloning with HTTPS works without this step.
4. Open the README of the current lab and follow it.

## Labs

| Lab | Session | Topic | Due |
|---|---|---|---|
| [lab01](lab01-arm-cortex-m/) | 1 | Arm Cortex-M3: boot, vector table, SysTick, NVIC, MPU, fault analysis (QEMU) | 31 Jan 2027 |

## New labs

Labs are released session by session. Fetch a new lab into your repository with

```bash
python3 tools/get_lab.py 02        # adds lab02-*/ and updates the shared files
git add -A && git commit -m "chore: add lab 02 starter"
```

`get_lab.py` never touches your work in other lab folders. If you changed a shared file
(for example the CI configuration), the new course version is saved next to it as `<file>.upstream`.

## How to hand in a lab

Everything happens in **your own private repository** – nothing is sent to the course repository.

1. Work on a branch, e.g. `git switch -c lab01/work`. Commit in small steps (at least one commit per task) and push.
2. Open a **pull request `lab01/work` → `main` in your repository** and merge it when you are done.
   The instructor's feedback appears as comments on this pull request.
3. Mark the version you hand in with a tag and push the tag:

   ```bash
   git tag -a lab01-submit -m "Lab 1 submission"
   git push origin lab01-submit
   ```

   Improved something before the deadline? Do **not** move the tag – add a numbered one:
   `git tag -a lab01-submit-2 -m "Lab 1, second submission" && git push origin lab01-submit-2`

**Graded is the highest-numbered `labNN-submit` tag created before the deadline** –
labs 1–4: **31 January 2027**, labs 5–8: **31 March 2027**.
Your repository is private – do not share your solutions.
AI tools are allowed for learning. If AI generated code or text in your submission (Labs 1–7), declare it
in `REPORT.md` in a short section **AI use**: which tool, for what, and how you checked the result.

## Layout

```
.devcontainer/      dev container: prebuilt course image (build-locally/ builds it from the Dockerfile)
cmake/              toolchain file for the Arm cross build
tools/get_lab.py    fetches newly released labs
tools/check.sh      runs all checks of the released labs locally (the same as CI)
labNN-*/            one folder per lab: README (tasks), REPORT.md (your answers), sources
```

## Build presets

| Preset | Builds | Since |
|---|---|---|
| `target` | bare-metal Arm firmware for QEMU (`cmake --preset target && cmake --build --preset target`) | Lab 1 |
