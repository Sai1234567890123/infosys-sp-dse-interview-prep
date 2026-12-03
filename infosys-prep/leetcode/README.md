# LeetCode list per Infosys topic

2,008 LeetCode problems (1,340 Medium, 648 Hard, 20 Easy) covering every pattern seen in the Infosys SP/DSE questions
(945-question sheet + 2026 papers). 141 are already linked to a real Infosys question.

- First 804 (`order` 1-804, `selected_804.json`): the core list, per-pattern quota by Infosys frequency plus DP seeds.
- Next 1,204 (`order` 805+, `why: extension`): every other free Medium/Hard LeetCode problem whose tags map to an Infosys pattern.
- `selected.json`: the full list in study-priority order (from `scripts/preselect.py` then `scripts/select.py`).
- `notes/notes_NN.jsonl`: per problem pattern, topics, rating, brief, key idea, steps, complexity, dry run, test status.
- `solutions/<id>.cpp`: C++ solution; everything below `// ---- tests ----` is the test harness
  (LeetCode examples, plus a random brute-force comparison for 1,816 of the 2,008). All 2,008 compile with
  `g++ -std=c++17 -O2` and print `OK <id>`.
- `leetcode_problems.csv`: everything in one table, with match % and prediction index
  (same formula as the Codeforces and Kumar K lists, `../scripts/score_kumar_k.py`).
- `scripts/build_lc.py BASE OUT`: builds `web_lc_data.json` and injects the "LeetCode (new)" tab into the guide page.
  Then `../playbook/inject_playbook.py OUT` adds the "Exam playbook (new)" tab.

Problem data came from the public neenza/leetcode-problems set and zerotrac contest ratings. Statements are
summarised in our own words; open LeetCode for the full text. Ratings marked as estimates are not contest ratings.
