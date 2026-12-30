"""Package only explicit release paths. Run from an audited clean source tree."""
from pathlib import Path
import zipfile,hashlib
root=Path(__file__).resolve().parents[1]
dist=root/'dist'
dist.mkdir(exist_ok=True)
plugin=root/'plugins/travel-recap-skill'
skill=plugin/'skills/travel-recap-skill'
files=['LICENSE','SKILL.md','agents/openai.yaml','assets/credits.txt','assets/demo.json','assets/offshore.json',
       'assets/sample-timeline.json','assets/sample.csv','assets/world.txt','references/formats.md','references/render.md',
       'scripts/draw.hpp','scripts/import_trips.py','scripts/models.hpp','scripts/recap.py','scripts/renderer.cpp','scripts/rhythm.py','scripts/routes.py']
manifests=['.claude-plugin/plugin.json','.codex-plugin/plugin.json']
repo=['.agents/plugins/marketplace.json','.claude-plugin/marketplace.json','.github/workflows/check.yml','.gitignore','.dockerignore',
      'Dockerfile','LICENSE','README.md','START-HERE-TH.md','docs/preview.jpg','docs/INSTALL.md','docs/PROMPTS.md','docs/RELEASE.md',
      'AGENTS.md','CLAUDE.md','tools/package.py','tests/test_recap.py']
checks=[]
def write(name,folder,entries,prefix):
    path=dist/name
    with zipfile.ZipFile(path,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=9) as z:
        for rel in sorted(entries):
            src=folder/rel
            if src.is_symlink() or not src.resolve().is_relative_to(folder.resolve()):raise ValueError(rel)
            data=src.read_bytes()
            obj=zipfile.ZipInfo(prefix+rel,(2026,1,1,0,0,0))
            obj.external_attr=0o100644<<16
            z.writestr(obj,data,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
    with zipfile.ZipFile(path) as z:
        if z.testzip() is not None:raise RuntimeError(name)
    checks.append(hashlib.sha256(path.read_bytes()).hexdigest()+'  '+name)
    print(name,path.stat().st_size)
plug=manifests+['skills/travel-recap-skill/'+p for p in files]
write('Travel-Recap-Skill.zip',skill,files,'travel-recap-skill/')
write('Travel-Recap-Skill-Plugin.zip',plugin,plug,'')
write('Travel-Recap-Skill-GitHub.zip',root,repo+['plugins/travel-recap-skill/'+p for p in plug],'Travel-Recap-Skill/')
(dist/'SHA256SUMS.txt').write_text('\n'.join(checks)+'\n')
