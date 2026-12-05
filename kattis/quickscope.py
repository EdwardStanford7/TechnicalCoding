global_env = dict()
nested_envs = [dict()]

num_lines_of_code = int(input())
for _ in range(num_lines_of_code):
    line = input()
    if line == "{":
        nested_envs.append(dict())
    elif line == "}":
        env_to_remove = nested_envs.pop()
        for var in env_to_remove:
            global_env[var].pop()
    elif line.startswith("DECLARE"):
        [_, name, typ] = line.split()
        if name in nested_envs[len(nested_envs) - 1]:
            print("MULTIPLE DECLARATION")
            exit()
        else:
            nested_envs[len(nested_envs) - 1][name] = [typ]

        if name in global_env:
            global_env[name].append(typ)
        else:
            global_env[name] = [typ]
    elif line.startswith("TYPEOF"):
        [_, name] = line.split()
        if name in global_env:
            list = global_env[name]
            length = len(list)
            if length > 0:
                print(list[len(list) - 1])
            else:
                print("UNDECLARED")
        else:
            print("UNDECLARED")
