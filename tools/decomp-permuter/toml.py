"""TOML compatibility shim for Python 3.11+ using standard library tomllib."""
import sys

if sys.version_info >= (3, 11):
    import tomllib
else:
    try:
        import tomli as tomllib  # type: ignore
    except ImportError:
        import toml as tomllib  # type: ignore

def load(f):
    if hasattr(f, 'read'):
        content = f.read()
        if isinstance(content, bytes):
            return tomllib.loads(content.decode('utf-8'))
        return tomllib.loads(content)
    raise TypeError("Expected file-like object")

def loads(s):
    if isinstance(s, bytes):
        s = s.decode('utf-8')
    return tomllib.loads(s)

def dump(obj, f):
    for k, v in obj.items():
        if isinstance(v, dict):
            f.write(f"[{k}]\n")
            for sub_k, sub_v in v.items():
                if isinstance(sub_v, str):
                    f.write(f'{sub_k} = "{sub_v}"\n')
                else:
                    f.write(f'{sub_k} = {sub_v}\n')
            f.write("\n")
        elif isinstance(v, str):
            f.write(f'{k} = "{v}"\n')
        else:
            f.write(f'{k} = {v}\n')
