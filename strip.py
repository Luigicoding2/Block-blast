import re

def remove_comments(text):
    pattern = r'//.*?$|/\*.*?\*/'
    return re.sub(pattern, '', text, flags=re.DOTALL | re.MULTILINE)

with open('src/main.c', 'r') as f:
    content = f.read()

# Also clean up multiple blank lines caused by removed comments
content = remove_comments(content)
content = re.sub(r'\n\s*\n', '\n\n', content)

with open('src/main.c', 'w') as f:
    f.write(content)

print('Comments stripped successfully!')
