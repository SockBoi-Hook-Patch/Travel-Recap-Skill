# Travel-Recap-Skill

Turn private trips into a vertical video that moves with your music. Use a worldwide offline map, one moving leg at a time, cumulative distance and optional offshore markers. No map key or fixed home base is required.

[คู่มือภาษาไทย](START-HERE-TH.md) · [Installation](docs/INSTALL.md) · [Prompts](docs/PROMPTS.md) · [Release checklist](docs/RELEASE.md)

![Synthetic examples of a Pacific crossing, European road trip and offshore flight](docs/preview.jpg)

## Download v1.0.0

[Skill ZIP](https://github.com/SockBoi-Hook-Patch/Travel-Recap-Skill/raw/refs/heads/main/downloads/Travel-Recap-Skill.zip) · [Plugin ZIP](https://github.com/SockBoi-Hook-Patch/Travel-Recap-Skill/raw/refs/heads/main/downloads/Travel-Recap-Skill-Plugin.zip) · [Source ZIP](https://github.com/SockBoi-Hook-Patch/Travel-Recap-Skill/archive/refs/heads/main.zip) · [Checksums](downloads/SHA256SUMS.txt)

Use the standalone skill ZIP for a skill uploader. For the marketplace installation, clone the repository or unpack the source ZIP. Run the following commands from the repository root.

```sh
codex plugin marketplace add .
codex plugin add travel-recap-skill@travel-recap-skill-local
```

For Claude Code, run `claude --plugin-dir ./plugins/travel-recap-skill` from the same directory. See [the installation guide](docs/INSTALL.md) for more options.

## Three things to give your agent

1. **Your trips.** Export your history or send a dated list. Pick a period and say which sensitive locations to hide. For Google Maps on iPhone or iPad, open your profile → Settings → Location & Privacy → Export Timeline data → Save to Files. On Android open system Settings → Location → Location services → Timeline → Export Timeline data. See [Google iOS](https://support.google.com/maps/answer/6258979?hl=en&co=GENIE.Platform%3DiOS) and [Google Android](https://support.google.com/maps/answer/6258979?hl=en&co=GENIE.Platform%3DAndroid). Menu names can vary.
2. **Your soundtrack.** Attach audio you have permission to use and choose the excerpt, or request a silent draft. Nothing in this release contains a user's song.
3. **Your story.** Explain the modes, missing legs, actual returns and stops. Request a distance audit first. Correct gaps before rendering. No industry, region or commute is assumed.

> Review my 2027 trips from the attached Timeline. I flew between cities, took the train to the coast and drove back. Exclude my commute. Ask about ambiguous transfers. Show estimated and recorded kilometres separately before making a 45-second vertical recap to the attached song.

## Quick local check

Run in the repository root with Python 3.10+. Use a different output path for each run.

```sh
python3 -m unittest discover -s tests -v
cd plugins/travel-recap-skill/skills/travel-recap-skill
python3 scripts/import_trips.py assets/sample-timeline.json --year 2027 --out ~/sample-candidates.json
python3 scripts/recap.py ~/sample-candidates.json --plan --out ~/sample-plan
```

The fictional transpacific example should produce one flight of about 8,286 km. Install the [media dependencies](docs/INSTALL.md) for video output. In the same skill directory run

```sh
python3 scripts/recap.py assets/demo.json --seconds 10 --split-july --out ~/demo-video
```

## What you get

- A reviewed itinerary and distance report from a supported Timeline variant, CSV, GeoJSON LineStrings, GPX tracks or assisted manual entry. See [input rules](plugins/travel-recap-skill/skills/travel-recap-skill/references/formats.md).
- Vertical H.264 video, 1080×1920 at 60 fps. Optional 720p30 copies and sequential Story clips. A single short master already serves as a Story.
- Beat analysis with manual overrides, energy-scaled zoom and a frame check. Best for steady-tempo audio. See [render controls](plugins/travel-recap-skill/skills/travel-recap-skill/references/render.md).
- Car, bus, aircraft and helicopter models. Other modes use markers and a mode label. English and Thai video text. A platform appears only if you supply its coordinates.
- A simplified world vector map within Web Mercator limits. The overview omits street detail and small geographic features. Supply permitted local XYZ PNGs for detailed imagery. Supply route geometry or a local OSRM driving server for realistic road paths. The map background does not calculate roads.

## Privacy and license

A timeline can expose your home, routines and workplace. Remove sensitive segments before sending files to a hosted service. Local processing works without uploading your data. Keep private files and outputs outside this repo. Outputs still show paths. Review them before sharing.

MIT for the code and documentation. Map polygons derived from [Natural Earth](https://www.naturalearthdata.com/about/terms-of-use/), public domain. Synthetic examples are illustrative. Bring your own audio, route and imagery rights. This project does not post to social networks.
