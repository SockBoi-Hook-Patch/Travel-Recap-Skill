# Run in the skill directory

Use Python 3.10+ for import and plan. For the renderer use Linux x86-64 or Ubuntu under WSL2, a C++17 compiler, FFmpeg with libx264 and AAC, ffprobe, Cairo, Pango, GObject, libyuv, NumPy and SciPy. Install only where permitted. Typical Ubuntu setup follows.

    sudo apt-get install python3 python3-venv python3-numpy python3-scipy g++ ffmpeg libcairo2 libpango-1.0-0 libpangocairo-1.0-0 libyuv0 fonts-noto-core

Use a fresh output directory each time. The sample geometry is fictional. It demonstrates animation and is not navigational data.

    python3 scripts/recap.py assets/demo.json --plan --out ~/recap-plan
    python3 scripts/recap.py assets/demo.json --seconds 10 --split-july --out ~/recap-demo
    python3 scripts/recap.py ~/private/reviewed.json --audio ~/private/music.mp3 --start 0 --seconds 54 --strength 1.1 --out ~/private/cut01

Omit --audio for silent output. --seconds sets length from 5 to 300 seconds, default 30. Provide enough audio and beats for all legs. Automatic tempo estimates assume steady pulse near 80–170 BPM. For half/double tempo errors, enter --bpm 128 or another measured value. --offset 0.175 is an example first beat in seconds relative to the selected cut. Use --drop-leg 4 to emphasize departure four. It changes emphasis only. To align a particular drop, compare departure_seconds to the desired time and adjust start time, weights or cut duration, then recheck. Use --strength 0.1 to 2 to reduce or increase punch. For varying tempo, cut separate sections.

Full output is H.264 1080×1920 at 60 fps. A cut under 60 seconds doubles as its own Story. Longer cuts auto-split near a departure or beat. --split-july requests two parts starting the second at the first leg in July or later. Use only if both halves contain legs and each clip fits 60 seconds. Lite copies are 720×1280 at 30 fps unless --no-lite is used. Allow for platform re-encoding.

Inspect plan.json for gaps, beats.csv for impulses, render.json for durations and video names. Check the first, middle and final frame, leg switches and month boundaries. Preview strong and soft sections. The script checks encoded durations, distance monotonicity and beat pulses. Report the actual outputs and any missing bands. Retain CREDITS.txt, required third-party attribution and any additional disclosures requested. No credentials or remote API keys are needed.

Bundled geometry is a simplified political overview without local streets, terrain or satellite imagery. For close views provide permitted 256px Web Mercator PNG tiles in a local z/x/y.png directory and set --xyz /absolute/path/to/tiles. Zoom 0–18 is selected from the view. Missing tiles fall back to the vector background. Supply top-level credit. Use data whose license permits your intended video output. Add a visible credit if required before publication. Never bulk download commercial map tiles. The route geometry is independent of the background.
