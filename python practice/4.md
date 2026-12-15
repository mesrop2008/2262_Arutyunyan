# Задачи олимп

## Задание 1

```python
def is_prime(num):
    if num < 2:
        return False
    for i in range(2, int(num**0.5) + 1):
        if num % i == 0:
            return False
    return True

n = int(input())

count = 0
current_num = 1

while count < n:
    current_num += 1
    if is_prime(current_num):
        count += 1

print(current_num)
```

## Задание 2

```python
def find_departure_day():
    n = int(input())
    schedule = list(map(int, input().split()))
    
    seen_dresses = set()
    
    for day in range(n):
        seen_dresses.add(schedule[day])
        if len(seen_dresses) == 3:
            return day + 1
            
    return n

print(find_departure_day())
```

## Задание 3

```python
def shorten_word():
    word = input().strip()
    
    max_count = -1
    target_char = ''
    
    for char in set(word):
        count = word.count(char)
        if count > max_count:
            max_count = count
            target_char = char
            
    return word.replace(target_char, '')

print(shorten_word())
```

## Задание 4

```python
def check_passwords():
    n = int(input())
    
    row1 = set("1234567890")
    row2 = set("qwertyuiop")
    row3 = set("asdfghjkl")
    row4 = set("zxcvbnm")
    
    for _ in range(n):
        password = set(input().strip())
        
        has_r1 = not password.isdisjoint(row1)
        has_r2 = not password.isdisjoint(row2)
        has_r3 = not password.isdisjoint(row3)
        has_r4 = not password.isdisjoint(row4)
        
        if has_r1 and has_r2 and has_r3 and has_r4:
            print("strong")
        else:
            print("weak")

check_passwords()
```

## Задание 5

```python
def solve_durak():
    trump_suit = input().strip()
    n = int(input())
    
    ranks = {
        "6": 6, "7": 7, "8": 8, "9": 9, "10": 10,
        "Jack": 11, "Queen": 12, "King": 13, "Ace": 14
    }
    
    results = []
    
    for _ in range(n):
        attack_rank, attack_suit = input().split()
        defend_rank, defend_suit = input().split()
        
        is_valid = False
        
        if attack_suit == defend_suit:
            if ranks[defend_rank] > ranks[attack_rank]:
                is_valid = True
        elif defend_suit == trump_suit:
            is_valid = True
            
        if is_valid:
            results.append("1")
        else:
            results.append("0")
            
    print(" ".join(results))

solve_durak()
```
