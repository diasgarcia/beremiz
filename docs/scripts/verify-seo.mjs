import { access, readdir, readFile } from 'node:fs/promises';
import path from 'node:path';

const SITE_URL = 'https://beremiz.diasgarcia.com';
const bookDir = path.resolve(process.cwd(), 'docs', 'book');

const REQUIRED_FILES = [
  'index.html',
  'sitemap.xml',
  'robots.txt',
  'llms.txt',
  'manifest.webmanifest',
  '_headers',
  '_redirects',
  'favicon.ico',
  'favicon-48x48.png',
  'favicon-96x96.png',
  'apple-touch-icon.png',
  'icon-192.png',
  'icon-512.png',
  'images/beremiz.png',
  'images/og-card.png',
];

const errors = [];

async function collectHtmlFiles(dir, baseDir = dir) {
  const entries = await readdir(dir, { withFileTypes: true });
  const files = [];
  for (const entry of entries) {
    const full = path.join(dir, entry.name);
    if (entry.isDirectory()) {
      files.push(...(await collectHtmlFiles(full, baseDir)));
    } else if (entry.isFile() && entry.name.endsWith('.html')) {
      files.push(path.relative(baseDir, full).split(path.sep).join('/'));
    }
  }
  return files.sort();
}

async function main() {
  for (const rel of REQUIRED_FILES) {
    try {
      await access(path.join(bookDir, rel));
    } catch {
      errors.push(`Arquivo obrigatório ausente em docs/book/: ${rel}`);
    }
  }

  const htmlFiles = await collectHtmlFiles(bookDir);
  const noIndexSet = new Set(['404.html', 'print.html', 'toc.html']);

  for (const rel of htmlFiles) {
    const html = await readFile(path.join(bookDir, rel), 'utf8');
    if (noIndexSet.has(rel)) {
      if (!html.includes('content="noindex, follow"')) {
        errors.push(`${rel}: faltou meta robots noindex`);
      }
      continue;
    }

    const expectedUrl =
      rel === 'index.html'
        ? `${SITE_URL}/`
        : rel.endsWith('/index.html')
          ? `${SITE_URL}/${rel.slice(0, -'index.html'.length)}`
          : rel.endsWith('.html')
            ? `${SITE_URL}/${rel.slice(0, -'.html'.length)}`
            : `${SITE_URL}/${rel}`;
    for (const needle of [
      `<link rel="canonical" href="${expectedUrl}">`,
      `<meta property="og:url" content="${expectedUrl}">`,
      `content="${SITE_URL}/images/og-card.png"`,
      '<meta name="twitter:card" content="summary_large_image">',
      '<script type="application/ld+json">',
      '<link rel="manifest" href="/manifest.webmanifest">',
    ]) {
      if (!html.includes(needle)) {
        errors.push(`${rel}: faltou ${needle}`);
      }
    }
  }

  const headers = await readFile(path.join(bookDir, '_headers'), 'utf8');
  for (const required of [
    'Strict-Transport-Security:',
    'X-Frame-Options: DENY',
    'X-Content-Type-Options: nosniff',
    'https://static.cloudflareinsights.com',
    'https://cloudflareinsights.com',
  ]) {
    if (!headers.includes(required)) {
      errors.push(`_headers: faltou diretiva ${required}`);
    }
  }

  const sitemap = await readFile(path.join(bookDir, 'sitemap.xml'), 'utf8');
  if (!sitemap.includes(`<loc>${SITE_URL}/</loc>`)) {
    errors.push('sitemap.xml: URL raiz ausente');
  }
  if (sitemap.includes('404.html') || sitemap.includes('print.html') || sitemap.includes('toc.html')) {
    errors.push('sitemap.xml: contém páginas noindex');
  }
  if (sitemap.includes('.html</loc>')) {
    errors.push('sitemap.xml: contém URL com sufixo .html (evitar 308 Pretty URLs no Cloudflare Pages)');
  }

  const robots = await readFile(path.join(bookDir, 'robots.txt'), 'utf8');
  if (!robots.includes(`Sitemap: ${SITE_URL}/sitemap.xml`)) {
    errors.push('robots.txt: faltou diretiva Sitemap');
  }

  if (errors.length > 0) {
    console.error('Falhas na auditoria de SEO:');
    for (const e of errors) console.error(`- ${e}`);
    process.exit(1);
  }

  console.log(`verify-seo OK: ${htmlFiles.length} HTMLs, ${REQUIRED_FILES.length} artefatos obrigatórios, _headers e _redirects validados.`);
}

main().catch((err) => {
  console.error(err);
  process.exit(1);
});
