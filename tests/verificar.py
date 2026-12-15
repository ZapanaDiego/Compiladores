"""Pruebas de integración. Ejecutar con Python 3.9+ y el binario ya compilado."""
import json
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parent
exe = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else root.parent / "lexlp.exe"
with TemporaryDirectory() as tmp:
    out = Path(tmp) / "output"
    def read(name):
        return (out / name).read_text(encoding="utf8").strip()

    cases = sorted(root.rglob("*.lp"))
    for case in cases:
        run = subprocess.run([exe, case], cwd=tmp, timeout=10, capture_output=True)
        phase = case.relative_to(root).parts[0]
        legacy = case.parent == root
        invalid = legacy or "invalidos" in case.parts or case.name.startswith("invalido_")
        assert run.returncode == int(invalid), (case, run.stderr)
        state = read("resultado_semantico.txt")
        if invalid and phase != "semantico":
            assert "NO EJECUTADO" in state, case
            lexical = case.stem in ("prueba_limite", "prueba_errores")
            assert ("RECHAZADO" in read("resultado_sintactico.txt")) == (not lexical), case
            continue
        assert "ACEPTADO" in read("resultado_sintactico.txt"), case
        assert json.loads(read("ast.json")), case
        assert read("tokens.txt"), case
        assert state == "PROGRAMA SEMÁNTICAMENTE " + ("INVÁLIDO" if invalid else "VÁLIDO"), case
        errors = read("errores_semanticos.txt").splitlines()[1:]
        assert bool(errors) == invalid, case
        if case.stem == "multiples_errores":
            assert len(errors) > 1
            print("Diagnósticos simultáneos:", len(errors))
        table = read("tabla_simbolos.txt").splitlines()
        assert table[0].split() == "Nombre Tipo Ancho Offset Contexto Categoría".split()
        if case.stem.startswith(("02_", "07_")):
            sizes = [tuple(map(int, row.split("\t")[2:4])) for row in table[1:]]
            assert sizes == ([(48,0),(40,48),(2,88),(4,90),(4,94)] if case.stem.startswith("02_")
                             else [(10000000000,0),(4,10000000000)]), sizes
        if case.stem.startswith("06_"):
            print("\n".join(table))
    print(len(cases), "programas verificados")
