# Step-by-Step Guide: Upgrading Your Existing GitHub Repo (or Pushing Fresh)

## Option A: Upgrade Your Existing Repo (Recommended)
Your current GitHub repository has flat root files (`code.py`, `sketch_nov26a.ino`, `frontend.html`, `Arduino Serials.txt`, `DATASET.txt`, `more about shodh.txt`, `shodh_rover_circuit_connections.txt`, `README.md`, `vercel.json`). Here is the cleanest way to upgrade it without losing commit history:

1. **Clone your existing repo** onto your PC:
   ```bash
   git clone https://github.com/<YOUR_USERNAME>/<YOUR_REPO>.git
   cd <YOUR_REPO>
   ```
2. **Remove the old flat files** so there are no duplicates:
   ```bash
   git rm "Arduino Serials.txt" "DATASET.txt" "code.py" "frontend.html" "more about shodh.txt" "shodh_rover_circuit_connections.txt" "sketch_nov26a.ino"
   ```
3. **Copy all files from the extracted `SHODH-smart-habitat-observation-and-data-harvester/` folder** into `<YOUR_REPO>/` (overwrite `README.md` and `vercel.json` when prompted).
4. **Update `<YOUR_USERNAME>`** inside `README.md` with your actual GitHub username.
5. **Commit and push the clean upgrade:**
   ```bash
   git add .
   git status
   git commit -m "refactor: organize SHODH v1.0.0 repo with calibrated code, schematics, CI & Vercel config"
   git push origin main
   ```

---

## Option B: Create a Brand-New Repository
1. Go to [github.com/new](https://github.com/new), name it **`SHODH-smart-habitat-observation-and-data-harvester`**, set to **Public**, and leave README / `.gitignore` / License **unchecked**.
2. Extract `SHODH_GitHub_Clean.zip`, open a terminal inside `SHODH-smart-habitat-observation-and-data-harvester/`, and run:
   ```bash
   git init
   git branch -M main
   git add .
   git commit -m "feat: initial release of SHODH autonomous rover v1.0.0"
   git remote add origin https://github.com/<YOUR_USERNAME>/SHODH-smart-habitat-observation-and-data-harvester.git
   git push -u origin main
   ```

---

## Final Polish (Takes 2 Minutes)
- **Check CI:** Open the **Actions** tab on GitHub and confirm `SHODH Repository CI` turns green.
- **Set About & Topics:** Click the gear icon next to **About** -> paste your Vercel URL (`https://shodh-smart-habitat-observation-and-data-harvester.vercel.app`) and add topics: `robotics`, `autonomous-rover`, `raspberry-pi-5`, `arduino`, `opencv`, `mobilenet-ssd`, `astar-pathfinding`, `iot`, `vercel`.
- **Publish `v1.0.0` Release:** Go to **Releases -> Create a new release**, tag `v1.0.0`, and attach your `shodh_research_paper.pdf` and `SHODH_Complete_Build_Manual.docx` as Release Assets.
- **Connect Vercel:** Import the repo at [vercel.com/new](https://vercel.com/new) (Framework: `Other`, Root: `./`) -> Deploy.
