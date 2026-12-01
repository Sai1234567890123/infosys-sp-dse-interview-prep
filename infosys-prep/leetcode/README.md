# LeetCode list per Infosys topic

804 LeetCode problems (594 Medium, 190 Hard, 20 Easy) covering every pattern seen in the Infosys SP/DSE questions
(945-question sheet + 2026 papers). 141 are already linked to a real Infosys question.

- `selected.json`: the list in study-priority order (from `scripts/preselect.py` then `scripts/select.py 1200`).
- `notes/notes_NN.jsonl`: per problem pattern, topics, rating, brief, key idea, steps, complexity, dry run, test status.
- `solutions/<id>.cpp`: C++ solution; everything below `// ---- tests ----` is the test harness
  (LeetCode examples, plus a random brute-force comparison for 659 of the 804).
- `leetcode_problems.csv`: everything in one table, with match % and prediction index
  (same formula as the Codeforces and Kumar K lists, `../scripts/score_kumar_k.py`).
- `scripts/build_lc.py BASE OUT`: builds `web_lc_data.json` and injects the "LeetCode (new)" tab into the guide page.

Problem data came from the public neenza/leetcode-problems set and zerotrac contest ratings. Statements are
summarised in our own words; open LeetCode for the full text. Ratings marked as estimates are not contest ratings.
