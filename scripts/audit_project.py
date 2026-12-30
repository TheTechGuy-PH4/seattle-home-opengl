"""Verify preserved coursework, asset bytes, and the scene's vertex transcription."""
from pathlib import Path
import argparse
import hashlib
import json
import re


def numbers(text):
    return [float(x.rstrip('fF')) for x in re.findall(r'[-+]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?[fF]?', text)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', type=Path, help='Optionally write the derived audit JSON.')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    manifest = json.loads((root/'docs/original-artifacts-manifest.json').read_text())
    for item in manifest['files']:
        path = root/item['preserved_path']
        if hashlib.sha256(path.read_bytes()).hexdigest() != item['sha256']:
            raise SystemExit(f'Preserved original differs: {path}')
    original = (root/'archive/coursework/CS330 Project.cpp').read_text()
    original = re.sub(r'//[^\n]*|/\*.*?\*/', '', original, flags=re.S)
    arrays = []
    for kind, name, body in re.findall(r'(GLfloat|GLushort)\s+(\w+)\[\]\s*=\s*\{(.*?)\};', original, re.S):
        arrays.append((name, numbers(body)))
    revised = (root/'src/scene.cpp').read_text()
    pattern = r'append_mesh\(scene, MeshData\{"([^"]+)", "([^"]+)", \{(.*?)\n    \}, \{([^}]+)\}, glm::vec2\(([^)]+)\)\}\);'
    meshes = re.findall(pattern, revised, re.S)
    if len(meshes) != 14 or len(arrays) != 28:
        raise SystemExit('Unexpected scene definition; review the audit parser and scene together.')
    report = {'original_commit': manifest['source_commit'], 'original_files_verified': len(manifest['files']),
              'active_meshes': len(meshes), 'original_triangles': 0, 'exact_duplicate_triangles_removed': 0,
              'maintained_triangles': 0, 'meshes': []}
    textures = set()
    for i, (name, texture, vertices, indices, scale) in enumerate(meshes):
        floats, idx = numbers(vertices), [int(x) for x in numbers(indices)]
        if floats != arrays[i*2][1] or idx != arrays[i*2+1][1]:
            raise SystemExit(f'Original vertex/normal/UV/index transcription differs: {name}')
        asset = root/'assets/textures'/texture
        preserved = root/'archive/coursework'/texture
        if asset.read_bytes() != preserved.read_bytes():
            raise SystemExit(f'Texture differs from the preserved source: {texture}')
        textures.add(texture)
        unique = {tuple(sorted(idx[j:j+3])) for j in range(0,len(idx),3)}
        count, duplicates = len(idx)//3, len(idx)//3-len(unique)
        report['original_triangles'] += count
        report['exact_duplicate_triangles_removed'] += duplicates
        report['maintained_triangles'] += len(unique)
        report['meshes'].append({'name': name, 'vertices': len(floats)//8, 'triangles': len(unique),
                                 'duplicates_removed': duplicates, 'texture': texture,
                                 'texture_sha256': hashlib.sha256(asset.read_bytes()).hexdigest()})
    report['used_textures'] = len(textures)
    report['marker'] = 'Separate eight-vertex / 36-index cube; not part of the preserved house geometry.'
    if args.write:
        args.write.parent.mkdir(parents=True,exist_ok=True)
        args.write.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(json.dumps({k:v for k,v in report.items() if k!='meshes'},indent=2))
    print('Verified preserved originals, all active vertex data, and used texture bytes.')


if __name__ == '__main__':
    main()
