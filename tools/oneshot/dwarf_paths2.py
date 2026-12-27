directories = {}
paths = set()


with open("out3.txt", "r") as f:
    while line := f.readline():
        line = line.strip()
        if line.startswith("include_directories["):
            idx = int(line.split("[")[1].split("]")[0].strip())
            path = line.split('"')[1].split('"')[0].strip().replace("\\\\", "/")
            directories[idx] = path
        if line.startswith("file_names["):
            name = f.readline().split('"')[1].split('"')[0].strip()
            idx = int(f.readline().split(":")[1].strip())
            if idx != 0:
                paths.add(directories[idx] + name)

for path in sorted(list(paths)):
    print(path)
