"""Only lossless complete-file transport or exact match replacement, no model executed code here."""
import re
def decode(raw, parent):
    raw=raw.replace('\r\n','\n')
    edits=re.findall(r'(?ms)^<<<<<<< SEARCH\n(.*?)^=======\n(.*?)^>>>>>>> REPLACE[ \t]*$',raw)
    if edits:
        if not parent or len(edits)!=len(re.findall('(?m)^<<<<<<< SEARCH',raw)):raise ValueError('incomplete edits')
        source=parent if parent.endswith('\n') else parent+'\n'
        for a,b in edits:
            if source.count(a)!=1:raise ValueError('expected one exact SEARCH match for '+a[:140])
            source=source.replace(a,b,1)
        method='edit'
    else:
        blocks=re.findall(r'(?ms)^```(?:c\+\+|cpp|C\+\+|cxx|cc)?[ \t]*\n(.*?)^```[ \t]*$',raw)
        if len(blocks)!=1:raise ValueError('need exactly one complete cpp block or SEARCH edits')
        source=blocks[0]
        method='rewrite'
    if '#include' not in source or not re.search(r'\bmain\s*\(',source) or source==parent:raise ValueError('no new complete file')
    if (len(source)>64800 or len(source.encode())>65000) and 'R"' not in source:
        # Only leading groups of four spaces, with no possible C++ raw literal.
        # Exclude escaped newlines that could make indentation part of a token.
        if not re.search(r'\\[ \t]*\n',source):
            compact=re.sub(r'(?m)^(?:    )+',lambda m:'\t'*(len(m[0])//4),source)
            assert compact.replace('\t','    ')==source.replace('\t','    ')
            if compact!=source:source=compact;method+='-tabs'
    if len(source)>64800 or len(source.encode())>65000:raise ValueError(f'length {len(source)} chars {len(source.encode())} bytes: shorten substantially')
    return source,method
def instruct(parent):
    return """\nSource transport: return exactly ONE full program in a cpp fence. When a nonempty parent is provided, an alternative transport may override full-text response. You may instead return ONLY one or several blocks like this (no fences), applying sequentially to that exact parent, unchanged matching lines including spaces. The transport reconstructs the full program BEFORE handing it to EvoX. Include a unique full-line context. No ellipses.
<<<<<<< SEARCH
one or more complete old lines
=======
replacement lines
>>>>>>> REPLACE
Prefer exact edits to transmitting a long copy. You may replace any functions, whole strategies, or rewrite the program. Keep complete source <64000 chars and <64000 UTF-8 bytes. Avoid incremental bloating. No other response text. """ if parent else "\nReturn one complete cpp block, preferably 12000 to 24000 characters or less. Keep it clear and compile-ready."
if __name__=='__main__':
    p='#include <cstdio>\nint main(){\n    return 1;\n}\n'
    change='<<<<<<< SEARCH\n    return 1;\n=======\n    return 0;\n>>>>>>> REPLACE\n'
    assert decode(change,p)[0]==p.replace('1','0')
    for test in [change+change,change.replace('1','2'),change[:45]]:
        try:decode(test,p)
        except ValueError:continue
        raise AssertionError(test)
    long=p.replace('    return 1;',('        // keep\n'*4100)+'    return 1;')
    compact,method=decode('```cpp\n'+long+'```\n','')
    assert method=='rewrite-tabs' and compact.replace('\t','    ')==long
    print('exact edits and indentation transport OK')
