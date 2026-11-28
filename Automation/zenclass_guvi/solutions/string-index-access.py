import sys

def main():
    data = sys.stdin.read().splitlines()
    if len(data) < 2:
        print("None")
        return
    
    s = data[0]
    try:
        idx = int(data[1])
    except ValueError:
        print("None")
        return
    
    # Use 1-based indexing
    idx_0based = idx - 1
    if 0 <= idx_0based < len(s):
        print(s[idx_0based])
    else:
        print("None")

if __name__ == "__main__":
    main()
