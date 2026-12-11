# Student Management System — WebAssembly edition
The browser version keeps the original C++ console project intact. Record operations are implemented in C++ (src/student.cpp), compiled to WebAssembly by GitHub Actions. HTML, CSS and JavaScript provide the interface and persist records in IndexedDB.

## Features
- Add, display, search, update and delete student records.
- Keep roll number, name, class/grade and marks (0–100).
- Prevent duplicate roll numbers.
- Save records locally in this browser using IndexedDB.

## Run locally
Install the Emscripten SDK, then run:
\`\`\`sh
emcc src/student.cpp -o student.js --bind -std=c++17 -O2 -sMODULARIZE=1 -sEXPORT_NAME=createStudentModule -sENVIRONMENT=web -sALLOW_MEMORY_GROWTH=1
python -m http.server 8000
\`\`\`
Run the server from this directory and visit http://localhost:8000.

## Deployment
The workflow at .github/workflows/deploy-student-site.yml compiles C++ and publishes this folder to GitHub Pages on pushes to the deployment branch, or manually from the Actions tab.

Records are browser-local, not shared between devices or users. Clearing site data removes these records. This is a client-side college-project deployment, not a multi-user server/database application.