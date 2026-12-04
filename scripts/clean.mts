import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

//* node --experimental-strip-types scripts/clean.mts

const FILES = [".class", ".exe"];
const SKIPPED_DIRECTORIES = new Set([".git", "node_modules"]);

function removeGeneratedFiles(directory: string): void {
  for (const entry of fs.readdirSync(directory, { withFileTypes: true })) {
    const fullPath = path.join(directory, entry.name);

    if (entry.isDirectory()) {
      if (!SKIPPED_DIRECTORIES.has(entry.name)) {
        removeGeneratedFiles(fullPath);
      }
    } else if (entry.isFile() && FILES.some((extension) => entry.name.endsWith(extension))) {
      fs.unlinkSync(fullPath);
      console.log(`Removed: ${fullPath}`);
    }
  }
}

const scriptsDirectory = path.dirname(fileURLToPath(import.meta.url));
const repositoryRoot = path.resolve(scriptsDirectory, "..");
const targetDirectory = process.argv[2]
  ? path.resolve(process.argv[2])
  : repositoryRoot;

removeGeneratedFiles(targetDirectory);
console.log(`Cleanup complete in ${targetDirectory}.`);
