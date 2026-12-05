num_items = int(input())
items = set([input() for _ in range(num_items)])

everything = True
if "keys" not in items:
    everything = False
    print("keys")
if "phone" not in items:
    everything = False
    print("phone")
if "wallet" not in items:
    everything = False
    print("wallet")

if everything:
    print("ready")
