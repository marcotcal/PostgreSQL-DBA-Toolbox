" Load C syntax
runtime! syntax/c.vim
unlet b:current_syntax

" ECPG keywords
syn match   ecpgKey "\<EXEC\>\s\+\<SQL\>"
syn keyword ecpgKey CONNECT
syn keyword ecpgKey DISCONNECT
syn keyword ecpgKey SELECT
syn keyword ecpgKey UPDATE
syn keyword ecpgKey DELETE
syn keyword ecpgKey INSERT
syn keyword ecpgKey VALUES
syn keyword ecpgKey DECLARE
syn match   ecpgKey "\<GROUP\>\s\+\<BY\>"
syn match   ecpgKey "\<ORDER\>\s\+\<BY\>"
syn keyword ecpgKey SECTION
syn keyword ecpgKey BEGIN
syn keyword ecpgKey END INTO
syn keyword ecpgKey CURSOR
syn keyword ecpgKey ALLOCATE
syn keyword ecpgKey DEALLOCATE
syn keyword ecpgKey GET
syn keyword ecpgKey DESCRIPTOR
syn keyword ecpgKey DESCRIBE
syn keyword ecpgKey CARDINALITY
syn keyword ecpgKey INDICATOR
syn keyword ecpgKey KEY_MEMBER
syn keyword ecpgKey LENGTH
syn keyword ecpgKey NAME
syn keyword ecpgKey NULLABLE
syn keyword ecpgKey PRECISION
syn keyword ecpgKey DATA VALUE
syn keyword ecpgKey SCALE TYPE
syn keyword ecpgKey OPEN
syn keyword ecpgKey PREPARE
syn keyword ecpgKey SET
syn keyword ecpgKey AUTOCOMMIT
syn keyword ecpgKey CONNECTION
syn keyword ecpgKey WHENEVER
syn keyword ecpgKey CLOSE
syn keyword ecpgKey FETCH FOR
syn keyword ecpgKey WHERE FROM
syn keyword ecpgKey THEN CASE
syn keyword ecpgKey WHEN DO
syn keyword ecpgKey NOTHING
syn keyword ecpgKey TRANSACTION
syn keyword ecpgKey COMMIT
syn keyword ecpgKey ROLLBACK
syn keyword ecpgKey START FREE
syn keyword ecpgKey BREAK STOP
syn keyword ecpgKey CALL
syn keyword ecpgKey SQLPRINT
syn keyword ecpgKey SQLWARNING
syn keyword ecpgKey SQLERROR
syn keyword ecpgKey GOTO GO TO
syn keyword ecpgKey FOUND
syn keyword ecpgKey USING
syn keyword ecpgKey GRANT
syn keyword ecpgKey REVOLKE
syn keyword ecpgKey USAGE
syn keyword ecpgKey ALL

" ECPG operators
syn keyword ecpgOp IN AND OR
syn keyword ecpgOp JOIN INNER
syn keyword ecpgOp LEFT OUTER
syn keyword ecpgOp ANY ARRAY
syn keyword ecpgOp BETWEEN NOT

" ECPG data types
syn keyword ecpgType VARCHAR
syn keyword ecpgType date
syn keyword ecpgType timestamp
syn keyword ecpgType interval
syn keyword ecpgType decimal
syn keyword ecpgType numeric
syn keyword ecpgType bytea

syn region ecpgSQL start=/\<EXEC\>\s\+\<SQL\>/ end=/;/ contains=ecpgSQLType,ecpgKey

syn keyword ecpgSQLType contained INTEGER INT BIGINT SMALLINT
syn keyword ecpgSQLType contained NUMERIC DECIMAL REAL FLOAT
syn keyword ecpgSQLType contained BOOLEAN BOOL
syn keyword ecpgSQLType contained VARCHAR CHAR CHARACTER TEXT
syn keyword ecpgSQLType contained BYTEA UUID JSON JSONB XML
syn keyword ecpgSQLType contained DATE TIME TIMESTAMP INTERVAL

" Style links
hi def link ecpgKey Keyword
hi def link ecpgOp Operator
hi def link ecpgType Type

" Update the color of SQL types to match the theme.
function! s:UpdateECPGSQLType()
    let l:gui_fg = synIDattr(hlID('Type'), 'fg', 'gui')
    let l:cterm_fg = synIDattr(hlID('Type'), 'fg', 'cterm')

    let l:cmd = 'highlight ecpgSQLType gui=italic cterm=italic'

    if !empty(l:gui_fg)
        let l:cmd .= ' guifg=' . l:gui_fg
    endif

    if !empty(l:cterm_fg)
        let l:cmd .= ' ctermfg=' . l:cterm_fg
    endif

    execute l:cmd
endfunction

augroup pgc_highlight
    autocmd!
    autocmd ColorScheme * call <SID>UpdateECPGSQLType()
augroup END

call s:UpdateECPGSQLType()

let b:current_syntax = "ecpg"
