import sys
from collections import defaultdict

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    
    rows = int(data[0])
    cols = int(data[1])
    first = list(map(int, data[2:2+cols]))
    second = list(map(int, data[2+cols:2+cols*2]))
    
    # Build order map: value -> list of indices in first row (in order of appearance)
    order_map = defaultdict(list)
    for i in range(cols):
        order_map[first[i]].append(i)
    
    # Build position counters for each value
    position_counters = {val: 0 for val in order_map}
    
    # Create result array
    result = [None] * cols
    
    # For each element in second row, place it in the result
    for val in second:
        if val in order_map and position_counters[val] < len(order_map[val]):
            pos = order_map[val][position_counters[val]]
            result[pos] = val
            position_counters[val] += 1
    
    # Handle case where some positions might not be filled (if second has fewer of a value than first)
    # Fill remaining with appropriate values
    for i in range(cols):
        if result[i] is None:
            result[i] = first[i]
    
    print(' '.join(map(str, first)))
    print(' '.join(map(str, result)))

if __name__ == "__main__":
    main()
