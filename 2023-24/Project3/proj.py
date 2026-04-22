#David Santos ist1107192
#Bernardo Nunes ist196843
from pulp import *

# Input processing for number of toys, number of packages, and maximum capacity
total_toys, total_packages, capacity_threshold = map(int, input().split())

# Initialize the linear programming problem for maximizing profit
profit_maximization = LpProblem(name="ProjASA", sense=LpMaximize)

# Input processing for toys, storing profit and stock
toy_collection = [(0, 0)]
for i in range(total_toys):
    profit_per_toy, stock_per_toy = map(int, input().split())
    toy_collection.append((profit_per_toy, stock_per_toy))

# Input processing for packages and calculation of available stock for each package
package_collection = [(0, 0, 0, 0)]
available_stock = [0]
for j in range(total_packages):
    toy_id1, toy_id2, toy_id3, package_profit = map(int, input().split())
    package_collection.append((toy_id1, toy_id2, toy_id3, package_profit))
    available_stock.append(min(toy_collection[toy_id1][1], toy_collection[toy_id2][1], toy_collection[toy_id3][1]))

# Variables for the quantity of each toy
toy_quantities = {}
for i in range(1, total_toys + 1):
    toy_quantities[i] = LpVariable(name="t%d" %i, lowBound=0, upBound=toy_collection[i][1], cat="Integer")

# Variables for the quantity of each package
package_quantities = {}
for j in range(1, total_packages + 1):
    package_quantities[j] = LpVariable(name="p%d" %j, lowBound=0, upBound=available_stock[j], cat="Integer")

# Define the objective function: Maximizing profit from selling toys and packages
profit_maximization += lpSum(toy_collection[i][0] * toy_quantities[i] for i in range(1, total_toys + 1)) + lpSum(package_collection[i][3] * package_quantities[i] for i in range(1, total_packages + 1))

# Adding constraint: Total quantity of toys and packages must not exceed the maximum capacity
profit_maximization += lpSum(toy_quantities[i] for i in range(1, total_toys + 1)) + lpSum(3 * package_quantities[i] for i in range(1, total_packages + 1)) <= capacity_threshold

# Adding constraint: Availability of toys in packages
toy_availability = {}
for k in range(1, total_packages + 1):
    toy_availability[k] = set(package_collection[k][:3])

aggregate_package_quantities = {}
for i in range(1, total_toys + 1):
   aggregate_package_quantities[i] = lpSum(package_quantities[j] for j in range(1, total_packages + 1) if i in toy_availability[j])

for i in range(1, total_toys + 1):
    profit_maximization += (toy_quantities[i] + aggregate_package_quantities[i] <= toy_collection[i][1])

# Solving the problem using GLPK solver
profit_maximization.solve(GLPK(msg=0))

# Outputting the optimized profit result
print(int(profit_maximization.objective.value()))