[K, R] = list(map(int, input().split()))
scores = list(map(int, input().split()))
teams = []
for i in range(3 * K):
    team = set()
    team.add(i + 1)
    teams.append(team)

for _ in range(R):
    [s1, s2] = list(map(int, input().split()))
    bullshit_worklist = set()
    for team in teams:
        if s1 in team or s2 in team:
            bullshit_worklist = bullshit_worklist.union(team)
            team.add(s1)
            team.add(s2)
        if len(team) > 3:
            flag = False

    for team in teams:
        for student in bullshit_worklist:
            if student in team:
                for add_student in bullshit_worklist:
                    team.add(add_student)
                break
        if len(team) > 3:
            print("Impossible")
            exit(0)

singles = set()
pairs = set()
triples = set()

for team in teams:
    if len(team) == 0:
        exit(-1)
    if len(team) == 1:
        singles.add(tuple(sorted(list(team))))
    if len(team) == 2:
        pairs.add(tuple(sorted(list(team))))
    if len(team) == 3:
        triples.add(tuple(sorted(list(team))))


def single_score(single):
    return scores[single[0] - 1]


def pair_score(pair):
    return scores[pair[0] - 1] + scores[pair[1] - 1]


singles = sorted(list(singles), key=single_score, reverse=True)
pairs = sorted(list(pairs), key=pair_score, reverse=True)

if len(pairs) > len(singles):
    print("Impossible")
    exit(0)

singles_idx = 0
pairs_idx = 0
while singles_idx < len(singles) or pairs_idx < len(pairs):
    num_singles_left = len(singles) - singles_idx
    num_pairs_left = len(pairs) - pairs_idx

    use_pair = True
    if num_pairs_left == 0:
        use_pair = False
    elif (
        num_singles_left > 3
        and (num_singles_left - 3) >= num_pairs_left
        and (
            pair_score((singles[singles_idx][0], singles[singles_idx + 1][0]))
            + single_score(singles[singles_idx + 2])
        )
        > (pair_score(pairs[pairs_idx]) + single_score(singles[singles_idx]))
    ):
        use_pair = False

    if use_pair:
        st1 = pairs[pairs_idx][0]
        st2 = pairs[pairs_idx][1]
        st3 = singles[singles_idx][0]
        triples.add((st1, st2, st3))
        singles_idx += 1
        pairs_idx += 1
    else:
        st1 = singles[singles_idx][0]
        st2 = singles[singles_idx + 1][0]
        st3 = singles[singles_idx + 2][0]
        triples.add((st1, st2, st3))
        singles_idx += 3

print("Possible")
for triple in triples:
    print(f"{triple[0]} {triple[1]} {triple[2]}")
