# Stable Marriage Algorithm (Gale-Shapley)

C++ implementation of the Gale-Shapley algorithm for solving the stable matching problem.

## Features

- Complete Gale-Shapley proposal/rejection cycle
- Round-by-round visualization of the matching process
- Shows proposals, acceptances, and rejections at each step
- Produces a stable matching where no pair would prefer to switch partners

## How It Works

The algorithm solves the stable marriage problem using two groups (represented as chess Kings and Queens), each with ranked preferences. Proposers (Queens) propose in order of preference; reviewers (Kings) accept or reject based on their own rankings. The process continues until all participants are matched.

## Build & Run

```bash
g++ -o stable_marriage Main.cpp -std=c++11
./stable_marriage
```

Or open the `.sln` file in Visual Studio.

## Example Output

```
Round 1

Queens proposal to:
(QC, QD, QH, QS)

Kings engaged to:
KC -> None
KD -> None
KH -> None
KS -> None

QC proposes to KS.
KS accepts QC because he is free.
...

Final Pairings:
KC is matched with QH.
KD is matched with QC.
KH is matched with QD.
KS is matched with QS.
```

## Data Structures Used

- `map<string, vector<string>>` — preference lists for each participant
- `queue<string>` — free proposers waiting to propose
- `map<string, string>` — current matchings (forward and reverse)
