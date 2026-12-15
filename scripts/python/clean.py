import os
import shutil

root = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
outputFolders = ("bin", "bin-int")

def Delete(folder : str):
    print(f"--> {folder}")
    shutil.rmtree(folder)

print(f"Deleting all build output in {root}")

buildDir = os.path.join(root, "Engine", "Build")
if os.path.exists(buildDir):
    Delete(buildDir)

for current, subdirs, files in os.walk(root):
    for name in outputFolders:
        if name in subdirs:
            Delete(os.path.join(current, name))
    subdirs[:] = [name for name in subdirs if name not in outputFolders and name != ".git"]
