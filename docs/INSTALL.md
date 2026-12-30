# Install once, run with your own files

Choose one adapter. Installing the skill and the plugin together can create duplicate entries. The GitHub source archive includes both plugin manifests. The single skill archive has one top-level travel-recap-skill folder. The plugin archive opens at its manifests. Do not use the entire GitHub archive as a single skill.

## Codex

With a CLI supporting local plugins, extract Travel-Recap-Skill-GitHub.zip and open the extracted Travel-Recap-Skill directory in a terminal. Keep this directory in place.

```sh
codex plugin marketplace add .
codex plugin add travel-recap-skill@travel-recap-skill-local
codex plugin list
```

Open a new session and select the skill or type `$travel-recap-skill` followed by your task. For skill-only use, put the extracted travel-recap-skill folder from Travel-Recap-Skill.zip under .agents/skills/ in your project, or ~/.agents/skills/ for a user-level setup. Avoid overwriting an existing folder. [Codex plugins](https://developers.openai.com/plugins/build/plugins) · [Local skills](https://learn.chatgpt.com/docs/build-skills)

## Claude Code

From the source root, use the current plugin folder for one session.

```sh
claude --plugin-dir ./plugins/travel-recap-skill
```

Try `/travel-recap-skill:travel-recap-skill` followed by a request. For marketplace use in Claude Code, run `/plugin marketplace add ./` then `/plugin install travel-recap-skill@travel-recap-skill-local`. After the repository is published, use `/plugin marketplace add OWNER/REPO` instead. Alternatively extract the single skill under .claude/skills/travel-recap-skill/ and call `/travel-recap-skill`. [Plugins](https://code.claude.com/docs/en/plugins) · [Marketplaces](https://code.claude.com/docs/en/plugin-marketplaces)

## Claude and ChatGPT

- **Claude** — If enabled, open Plugins → Add → Upload plugin and select Travel-Recap-Skill.zip for the standalone skill. [Claude help](https://support.claude.com/en/articles/12512180-using-skills-in-claude)
- **ChatGPT** — If your workspace supports skills, open Plugins → Skills → Add → Upload from your computer. Use the standalone skill package in the format your upload dialog accepts. Users who already have Travel-Recap-Skill installed can invoke it directly.
- **Fallback** — If an upload is unavailable, extract the skill and attach SKILL.md and its two reference documents as context. Use the prompt below. Hosted environments vary in compiler, storage, media and execution support. They can prepare a plan even if the render must run elsewhere.

## Other agents

Use the extracted folder in an [Agent Skills](https://agentskills.io/) compatible harness, or ask an agent with filesystem access to read SKILL.md. If it only accepts text, use this instruction.

> Follow Travel-Recap-Skill. Ask for my trip history, music and explanation of travel modes. Return a chronological reviewed.json in the documented format, a distance audit, unresolved items and a local command. Only claim a rendered video if you ran and verified it.

## Video runtime

The importer and planner use Python 3.10+ standard libraries. The renderer targets Linux x86-64. Windows users can run Ubuntu in WSL2. macOS users can use an Ubuntu VM or a Linux container. The instructions below assume a terminal in the source root.

```sh
sudo apt-get update
sudo apt-get install -y python3 python3-numpy python3-scipy g++ ffmpeg libcairo2 libpango-1.0-0 libpangocairo-1.0-0 libyuv0 fonts-noto-core
cd plugins/travel-recap-skill/skills/travel-recap-skill
python3 scripts/recap.py assets/demo.json --seconds 10 --split-july --out ~/recap-demo
```

For standalone skill users, run the Python command inside the folder containing SKILL.md. You can run the commands from [the render guide](../plugins/travel-recap-skill/skills/travel-recap-skill/references/render.md) directly.

### Optional Docker recipe

Build from the source root. Docker needs network access to install dependencies at build time. The example render runs offline. Place input files under ~/recap-private. The output directory must be new.

```sh
docker build -t travel-recap-skill .
docker run --rm --network none --user "$(id -u):$(id -g)" -v "$HOME/recap-private:/work" travel-recap-skill /work/reviewed.json --audio /work/music.mp3 --seconds 45 --out /work/video01
```

### Troubleshooting

- Missing media libraries or blocked code execution — keep the reviewed JSON and run it locally. A plugin does not install system packages.
- Empty or duplicated history — inspect importer notes, date offsets, overlapping activity and path records. Reconcile them with the traveller before proceeding.
- Missing roads — provide a track or your own local driving router. Never submit a private location to a public routing service without consent.
- Timing feels wrong — confirm the chosen excerpt, try a measured BPM and first beat offset. Use a longer cut if there are more trips than beats.
- Existing output folder — choose a fresh name. The renderer avoids overwriting earlier versions.
