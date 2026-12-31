# Vault Server, modification du 31 décembre 2026. Argument : archive Web Vault 2026.11.5.
import zipfile,sys
with zipfile.ZipFile(sys.argv[1]) as src,zipfile.ZipFile(sys.argv[2],'x') as out:
 for f in src.infolist():
  data=src.read(f)
  if f.filename=='index.html':
   assert data.count(b'</app-root>')==1
   data=data.replace(b'</app-root>',b'</app-root><link rel="stylesheet" href="vault-notice.css"><a id="vault-notice" download href="vault-sources-220.zip">Sources et licences / Source code (ZIP)</a>')
  out.writestr(f,data)
 out.writestr('vault-notice.css','#vault-notice{position:fixed;bottom:4px;right:6px;z-index:1000;background:#fff;color:#16498a;padding:4px 8px;border-radius:6px;font:12px sans-serif;text-decoration:underline}#vault-notice:focus{outline:2px solid #16498a}')
