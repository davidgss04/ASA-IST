########################################################################################
# IST - ASA 25/26 - Proj 3 - tp11 - Afonso Bastos ist1111139 - David Santos ist1107192 #
########################################################################################
from pulp import LpProblem, LpMinimize, LpVariable, LpBinary, lpSum, GLPK, LpStatus

#n -> number of teams, m -> number of matches already played
n, m = map(int, input().split())
initial_points = [0 for _ in range(n)]
total_games = [(i, j) for i in range(1, n+1) for j in range(1, n+1) if i != j]
already_played = []
for _ in range(m):
    home, visitor, winner = map(int, input().split())
    already_played.append((home, visitor))
    if winner == 0: # the game is a draw
        initial_points[home - 1] += 1
        initial_points[visitor - 1] += 1
    else:
        initial_points[winner - 1] += 3

remaining = list(set(total_games) - set(already_played))

iterations = n
if len(remaining) == 0:
    iterations = 0
    max_score = max(initial_points)
    for t in range(1, n + 1): print(0 if initial_points[t - 1] == max_score else -1)

for current_team in range(1, iterations + 1):

    prob = LpProblem(f"Minimize_team_{current_team}", LpMinimize)

    stats = [{'points': [], 'wins': [], 'draws': []} for _ in range(n)]
    for (i, j) in remaining:
        x1 = LpVariable(f'p{current_team}_match_{i}_vs_{j}_winner_{i}', cat=LpBinary) # team i wins
        x2 = LpVariable(f'p{current_team}_match_{i}_vs_{j}_winner_{j}', cat=LpBinary) # team j wins
        x3 = LpVariable(f'p{current_team}_match_{i}_vs_{j}_draw', cat=LpBinary) # draw
        
        prob += x1 + x2 + x3 == 1

        stats[i - 1]['wins'].append(x1)
        stats[j - 1]['wins'].append(x2)
        stats[i - 1]['draws'].append(x3)
        stats[j - 1]['draws'].append(x3)
        stats[i - 1]['points'].append(3*x1 + x3) # number of points for team i
        stats[j - 1]['points'].append(3*x2 + x3) # number of points for team j

    for team in range(1, n + 1):
        if team != current_team:
            prob += \
            (initial_points[current_team - 1] + lpSum(stats[current_team - 1]['points']) >= \
            initial_points[team - 1] + lpSum(stats[team - 1]['points']))

    #Objective
    prob += lpSum(stats[current_team - 1]['wins'])
    # Solve
    prob.solve(GLPK(msg=False))
    if LpStatus[prob.status] != 'Optimal': print(-1)
    else: 
        result = prob.objective.value()
        print(0 if result == None else int(result))