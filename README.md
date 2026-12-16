# Course Registration Book | Windows web interface

1. Extract the entire ZIP and open Start.cmd. Node.js 20+ must already be available.
2. Keep the terminal open. If the browser does not open, visit http://127.0.0.1:3287
3. Sign in as 2025066 (Afifah Sheikh) with demo, or choose Admin and enter admin123.
   Reg numbers are 2025 followed by 3 digits. Use Create account for a new student.
4. Stop the server with Ctrl+C. Run only one interface and one session at a time.

The site runs offline. No database, npm install or cloud account is needed to run it.
The bundled executable is the original Windows C++ console program. Start.cmd runs
server.cjs, which sends menu choices to that program and reads the resulting CSVs.
React displays the catalog, reports and schedule from those files. C++ performs
changes and eligibility checks. Keep the menu text and numbers consistent with
server.cjs if you edit C++. The adapter depends on them. Refreshing requires login.
Use dummy ASCII data only. Keep a backup of data before experimenting.

App.jsx contains the React components. web contains the compiled bundle, local
font, original SVG campus art and stylesheet. To rebuild only after editing JSX,
run these commands from this folder with npm and internet access.

    npm install --no-save react@18.3.1 react-dom@18.3.1 lucide-react@1.92.0 esbuild@0.28.2
    npx esbuild App.jsx --bundle --minify --outfile=web/app.js

## Assessment limits

The instructor document assigns 40% to implementation, 40% to registration,
documentation and GitHub, and 20% to viva. The interface is a demonstration aid.
Show the C++ source for the DSA work. The web view uses JavaScript for display
filtering, ordering and summaries. Use the console to demonstrate the C++ BST
listing, merge sort timetable and report traversals directly.
The roadmap references a separate detailed requirements matrix which was not
included. This package cannot certify every numbered requirement.

# University Course Registration | CS-222

Extract the ZIP first. Open registration.exe inside Registration on Windows.
Keep data beside the program. To rebuild from that folder with MinGW g++:

    g++ -std=c++17 -Wall -Wextra -static *.cpp -o registration.exe

Never compile only main.cpp. The functions live in the other .cpp files, so g++ main.cpp gives undefined reference errors.

Use reg nos 2025066, 2025001, 2025002, 2025003 with password demo. Choose Admin and enter admin123.
These passwords are plain text for a local classroom demo. Use fictional data only.
Run one copy at a time. Each save rewrites six CSV files. Extract a fresh copy to reset.
Search and IDs are case-sensitive. Text fields cannot contain commas.

## Five-minute demo

Run registration.exe. It greets you and asks: 1 Student or 2 Admin.
1. Student > 1 Login as 2025066 / demo. Choose 1 See courses offered, semester 2.
2. Choose 2 Enroll in a course, type CS112. Then 4 to see your current courses, 5 for the timetable.
3. Choose 3 Drop a course, type CS112. Choose 0 to log out.
4. Student > 2 Create account with a reg no like 2025100.
5. Admin (password admin123) > 1 See courses offered, 10 Seat summary, 11 All student records.

## Feature and function map

| Role | File | What to explain |
|---|---|---|
| Student | 01_login.cpp | registerStudent checks uniqueness with findStudent. bucket selects a chain. login compares passwords. |
| Student | 02_catalog.cpp | findCourse searches by code. catalog visits left, root, right and filters by title. showCourse includes seats, meetings and requirements. |
| Student | 03_enrollment.cpp | eligible checks duplicates, completion, prerequisites, credits and clashes. enroll checks capacity. drop releases a seat. |
| Both | 04_prerequisites.cpp | prerequisites lists missing direct requirements. addRequirement uses reaches for DFS cycle prevention. referenced protects dependencies. |
| Both | 05_waitlist.cpp | joinQueue checks duplicates. enqueue adds at rear. peek and dequeue use the front. promote rechecks eligibility and saves a login notice. |
| Student | 06_timetable.cpp | appendSlots collects meetings. mergeSort orders by day and start. timetable displays classes or finds a clash. |
| Both | 07_records.cpp | List supports add, contains and remove. records shows both lists and credits. Admin complete records prior work or finishes an enrollment. |
| Admin | 08_admin.cpp and reports.cpp | admin checks access and routes edits. readDetails validates meetings. insertCourse and eraseCourse are in 02_catalog.cpp. roster lists students and queue order. summary shows seat counts. |
| System | main.cpp, system.h, files.cpp | ask and number validate input. studentMenu restricts student actions. load rebuilds links. save and writeTree persist changes. cleanup releases nodes. |

## Rules and data

LIMIT in system.h is 21 credit hours per semester.
Courses are the GIKI BS Software Engineering semester 1 and 2 plan (UG Prospectus 2024). A course has 1 to 3 weekly meetings.
Monday is 1 and Sunday is 7. Enter minutes after midnight, e.g. 540 for 9 am.
Only capacity can change on active courses. History locks course details and deletion.
A course required elsewhere cannot be deleted. Completed courses cannot be repeated.
Admin can enter prior completions directly. Students who become ineligible lose their queue place when considered.
The project uses the eight roadmap features. The instructor lists other DSA examples such as stacks,
array queues and doubly linked lists. These are outside this implementation.

CSV files have no header. Keep all six files present, even when empty.
- students stores ID, name, password and optional notice.
- courses stores code, title, department, credits, semester, capacity, meeting count, then day/start/end triples.
- prereqs stores required code followed by dependent code.
- completed, enrollments and waitlists store student ID followed by course code in each row.

## Viva notes

For fixed-length keys, student lookup averages O(1), worst O(S) for S students in one chain.
Course lookup costs O(h) for tree height h, worst O(C) for C sorted insertions.
Catalog traversal visits O(C) nodes plus title matching and output.
List insertion costs O(1), search and deletion O(R) for R entries.
Queue insertion and removal cost O(1), duplicate checking O(W) for W waiting students.
Checking P prerequisites against H completions costs O(PH).
DFS visits up to C courses and E edges, with a BST lookup per edge, O(C + E h).
Sorting K meetings takes O(K log K) time and O(K) temporary space, followed by an O(K) scan.
Collecting meetings and summing credits each require O(R h) for R current courses.
Saving takes time proportional to all stored data, even after a single change.

The instructor separately grades documentation, forms, GitHub contributions and viva.
This guide covers the code. Use the official Word template and your team's own screenshots and commit history.

