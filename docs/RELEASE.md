# Prepare a GitHub release

Only publish the contents of Travel-Recap-Skill-GitHub.zip, including the hidden .agents, .claude-plugin and .github folders. The extracted directory is the repository root. Keep it separate from your private work. No publishing takes place when you use the skill.

1. Review LICENSE. The template uses MIT for the project and public-domain Natural Earth map geometry. Confirm the intended copyright holder and license before distributing. Do not include other people's imagery, music or personal information.
2. Review both plugin manifests, the two marketplace files and version strings. The local marketplace name is travel-recap-skill-local. No account name is embedded.
3. Run the tests and package script below. The release allowlist is in tools/package.py. Archive checksums are saved in dist/SHA256SUMS.txt. Never include original Timeline files, real travel JSON, exact home/work locations, music, credentials, personal links or user videos. Review screenshots and metadata.
4. Inspect the staged file list and diff before the first commit. The optional workflow runs tests and builds the container on GitHub. Review it before enabling Actions.
5. Only when you are ready to publish, create the repository with your chosen visibility. The example starts private. Review the repository before making it public. Upload the three ZIP files and checksums to a tagged release.

```sh
python3 -m unittest discover -s tests -v
python3 tools/package.py
git init -b main
git add .agents .claude-plugin .github .dockerignore .gitignore AGENTS.md CLAUDE.md Dockerfile LICENSE README.md START-HERE-TH.md docs plugins tests tools
git diff --cached --stat
git diff --cached --name-only
```

The following commands create remote resources. Use only after your review, with your own GitHub account and an available repository name.

```sh
git commit -m "Release Travel-Recap-Skill 1.0.0"
gh repo create travel-recap-skill --private --source=. --remote=origin --push
gh release create v1.0.0 dist/*.zip dist/SHA256SUMS.txt --title "Travel-Recap-Skill 1.0.0" --generate-notes
```

For public release, verify permissions and change repository visibility in GitHub settings. A GitHub release alone does not list a plugin in a vendor's public directory. Never ask contributors to upload raw location histories to issues. Use synthetic fixtures for bug reports.
