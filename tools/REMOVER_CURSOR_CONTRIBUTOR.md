# Remover cursoragent dos Contributors no GitHub

O GitHub associa contribuidores a commits que **já foram enviados**, inclusive
`Co-authored-by: Cursor <cursoragent@cursor.com>`. Mesmo após `git push --force`,
o cache de Contributors pode manter o `cursoragent` por horas ou indefinidamente.

## Estado atual deste repositório

- `main` tem **1 commit** limpo: autor `gethigheasy <we5705988@gmail.com>`
- Sem `Co-authored-by` no histórico publicado
- `git-filter-repo` já foi aplicado com `tools/mailmap.txt`

Se o Cursor ainda aparece na barra lateral, use uma das opções abaixo.

---

## Opção A — Esperar (pode funcionar)

Recarregue a página com Ctrl+F5 e aguarde até 24h. O GitHub recalcula Contributors
de tempos em tempos.

---

## Opção B — Verificar Collaborators (diferente de Contributors)

1. Repositório → **Settings** → **Collaborators**
2. Se `cursoragent` estiver listado, remova manualmente

---

## Opção C — Recriar o repositório (solução definitiva)

Esta é a forma mais confiável de zerar a lista de Contributors.

### 1. Apagar o repo no GitHub

1. https://github.com/gethigheasy/bridgenautica/settings
2. Role até **Danger Zone**
3. **Delete this repository**
4. Confirme digitando `gethigheasy/bridgenautica`

### 2. Criar de novo (vazio)

1. https://github.com/new
2. Nome: `bridgenautica`
3. **Sem** README, .gitignore ou license (já existem localmente)
4. Public

### 3. Enviar o histórico limpo

```powershell
cd D:\Bridgenautica

git remote remove origin 2>$null
git remote add origin https://github.com/gethigheasy/bridgenautica.git
git push -u origin main
```

### 4. Evitar que o Cursor volte

Faça commits **no terminal**, não pelo Agent:

```powershell
git add .
git commit -m "sua mensagem"
git push
```

O Cursor Agent adiciona automaticamente:

```
Co-authored-by: Cursor <cursoragent@cursor.com>
```

Isso faz o `cursoragent` voltar a aparecer como contribuidor.

---

## Ferramentas já usadas neste projeto

```powershell
pip install git-filter-repo

git filter-repo --force `
  --mailmap tools/mailmap.txt `
  --message-callback "import re; message = re.sub(br'(?m)^Co-authored-by: Cursor <cursoragent@cursor.com>\s*\n?', b'', message); return message"

git remote add origin https://github.com/gethigheasy/bridgenautica.git
git push --force origin main
```
