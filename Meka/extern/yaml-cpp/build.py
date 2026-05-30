import os, subprocess
from subprocess import CompletedProcess
from os import walk

#========= Helpers =========

def find_all(path: str, query: list[str]) -> list[str]:
    """ get the file paths within the given 'path' that end with anything in 'query'."""
    obj_file_paths: list[str] = []
    
    for dirpath, _, filenames in os.walk(path):
        for file in filenames:
            if file.endswith(query):

                relative_dir: str = os.path.relpath(dirpath, path)
                if relative_dir == ".":
                    full_path: str = os.path.join(path, file)
                else:
                    full_path: str = os.path.join(path, relative_dir, file)
                obj_file_paths.append(full_path)
    return obj_file_paths

def should_recompile(src_path: str, obj_path: str) -> bool:
    """ check if the src needs recompilation. """
    return not os.path.exists(obj_path) or os.path.getmtime(src_path) > os.path.getmtime(obj_path) 



#====== Build steps =======

# make the temporary folder for the object files
if not os.path.exists("tmp\\", [".cpp"]):
    os.system("mkdir tmp")

# get all the .cpp file paths
for i, f in enumerate(find_all("src\\")):
    source: str = f
    destination: str = os.path.join("tmp", f.split("\\")[-1].split(".")[0] + ".o")

    if (should_recompile(source, destination)):
        print(f"\033[1;30m[{i}] compiling:\033[0m \033[1;32m{source}\033[0m")

        cmd: str = f"g++ -std=c++17 -c -O2 {source} -I./include/ -o {destination}"

        result: CompletedProcess = subprocess.run(cmd)
        if result.returncode != 0:
            print(f"\033[1;31mFailed:\033[0m {result.stderr}.")
            break
    else:
        print(f"\033[1;30m[{i}] no need to recompile:\033[0m \033[1;31m{source}\033[0m")

# build the static library
static_lib: str = "libYaml_cpp.a"

if os.path.exists(static_lib):
    os.remove(static_lib)

cmd: str = f"ar rcs {static_lib} {"".join([f" {x}" for x in find_all("tmp\\", [".o"])])}"
if result.returncode != 0:
            print(f"\n\033[1;30mFailed:\033[0m \033[1;32mFailed to build lib/libSprocket.a\033[0m")