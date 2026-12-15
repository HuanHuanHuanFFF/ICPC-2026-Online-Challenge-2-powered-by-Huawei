using namespace System.Windows.Automation

# From the repo root: .\tools\submit.ps1 .\research\solvers\CF2291A-Legacy-Start-Unknown-V5.cpp
# Default: verify a full round trip through the form and clear it. -Submit sends once.
[CmdletBinding()]
param(
    [Parameter(Mandatory, Position=0)][string]$Source,
    [switch]$Submit,
    [long]$ResumeVerifiedAfter
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -AssemblyName UIAutomationClient,UIAutomationTypes
$state = Join-Path (Split-Path $PSScriptRoot) 'build\cf2291'
$target = Get-Content -LiteralPath "$state\submit-edge.json" -Raw | ConvertFrom-Json
$base = 'https://codeforces.com/contest/2291'
$title = 'ICPC 2026 Online Challenge 2 powered by Huawei'
$problem = 'A - Multi-Agent Collaboration Routing'
$language = 'GNU G++23 14.2 (64 bit, msys2)'
$desc = [TreeScope]::Descendants

function Normalize([string]$text) { $text.Replace("`r`n","`n").Replace("`r","`n") }
function Kind($type) { [PropertyCondition]::new([AutomationElement]::ControlTypeProperty, [ControlType]::$type) }
function ById($page, $id) {
    $page.FindFirst($desc, [PropertyCondition]::new([AutomationElement]::AutomationIdProperty, $id))
}
function ValueOf($element) { $element.GetCurrentPattern([ValuePattern]::Pattern).Current.Value }
function InvokeControl($element) { $element.GetCurrentPattern([InvokePattern]::Pattern).Invoke() }
function EditorMatches($element, [string]$expected) {
    # Edge truncates ValuePattern reads at 10,000 UTF-8 bytes. TextPattern exposes
    # the entire document, sometimes followed by a paragraph terminator.
    if (!$expected.Length) { return (ValueOf $element).Length -eq 0 }
    $range = $element.GetCurrentPattern([TextPattern]::Pattern).DocumentRange
    $text = Normalize ($range.GetText(-1))
    return [string]::Equals($text, $expected, [StringComparison]::Ordinal) -or
           [string]::Equals($text, $expected + "`n", [StringComparison]::Ordinal)
}
function WriteEditor($element, [string]$text) {
    $pattern = $element.GetCurrentPattern([ValuePattern]::Pattern)
    $pattern.SetValue($text)
    $timer = [Diagnostics.Stopwatch]::StartNew()
    do {
        Start-Sleep -Milliseconds 100
        if (EditorMatches $element $text) { return }
    } while ($timer.Elapsed.TotalSeconds -lt 5)
    throw 'Editor readback did not match. Check the draft in Edge.'
}
function SwitchEditor($page, $toggle, $desired) {
    $toggle.Toggle()
    $timer = [Diagnostics.Stopwatch]::StartNew()
    do {
        Start-Sleep -Milliseconds 100
        $plain = ById $page 'sourceCodeTextarea'
        if ($toggle.Current.ToggleState -eq $desired -and [bool]$plain -eq ($desired -eq [ToggleState]::On)) {
            return
        }
    } while ($timer.Elapsed.TotalSeconds -lt 4)
    throw 'Timed out switching the Codeforces editor.'
}
function WaitEditorControl($page, $id) {
    # The accessible document may appear before the editor controls.
    $timer = [Diagnostics.Stopwatch]::StartNew()
    do {
        if ((ValueOf (GetPage)) -cne "$base/submit") { throw 'Submission page changed during initialization.' }
        $item = ById $page $id
        if ($item -and $item.Current.IsEnabled) { return $item }
        Start-Sleep -Milliseconds 120
    } while ($timer.Elapsed.TotalSeconds -lt 6)
    throw "Editor control not ready: $id"
}
function GetPage {
    if ($window.Current.ProcessId -ne $target.process) { throw 'Dedicated window changed.' }
    $window.FindFirst($desc, (Kind Document))
}
function WaitPage($url, $seconds=12) {
    $timer = [Diagnostics.Stopwatch]::StartNew()
    $refocused = $false
    do {
        try {
            $page = GetPage
            # Edge sometimes leaves its accessibility tree detached after navigation.
            # Re-select the same tab once, without reloading or re-sending the form.
            if (!$page -and !$refocused -and $timer.Elapsed.TotalSeconds -gt 2) {
                $refocused = $true
                $tabsHere = $window.FindAll($desc, (Kind TabItem))
                $standings = @($tabsHere | Where-Object { $_.Current.Name.StartsWith("Standings - $title - Codeforces") })
                $active = @($tabsHere | Where-Object {
                    ($_.Current.Name.StartsWith('Submit Code - Codeforces') -or
                     $_.Current.Name.StartsWith("Status - $title - Codeforces")) -and
                     $_.GetCurrentPattern([SelectionItemPattern]::Pattern).Current.IsSelected
                })
                if ($active.Count -eq 1 -and $standings.Count -eq 1) {
                    $standings[0].GetCurrentPattern([SelectionItemPattern]::Pattern).Select()
                    Start-Sleep -Milliseconds 300
                    $active[0].GetCurrentPattern([SelectionItemPattern]::Pattern).Select()
                }
            }
            if ($page -and (ValueOf $page) -ceq $url) {
                $header = $page.GetCurrentPattern([TextPattern]::Pattern).DocumentRange.GetText(1600)
                if ($header.Contains($title) -and $header.Contains('Contestant') -and
                    $header -match ('(?m)^' + [regex]::Escape($target.account) + ' \|') -and
                    $header -match '(?m)^(Contest is running|\u6bd4\u8d5b\u8fdb\u884c\u4e2d)\s*$') {
                    return $page
                }
            }
        } catch [ElementNotAvailableException] { }
        Start-Sleep -Milliseconds 200
    } while ($timer.Elapsed.TotalSeconds -lt $seconds)
    throw "Cannot verify active contest, account and $url. Check the dedicated Edge tab."
}
function Follow($page, $url) {
    foreach ($link in $page.FindAll($desc, (Kind Hyperlink))) {
        if ((ValueOf $link) -ceq $url) {
            InvokeControl $link
            return
        }
    }
    throw "Missing contest link: $url"
}
function LatestId($page) {
    foreach ($link in $page.FindAll($desc, (Kind Hyperlink))) {
        $name = $link.Current.Name
        if ($name -match '^\d+$' -and (ValueOf $link) -ceq "$base/submission/$name") {
            return [long]$name
        }
    }
    throw 'Cannot identify the most recent submission.'
}
function VerifyPrevious([long]$expected) {
    if ($expected -le 0 -or $target.account -cne 'HuanF') { throw 'Unknown previous submission or account.' }
    $history = Invoke-RestMethod 'https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=10' -TimeoutSec 15
    if ($history.status -cne 'OK' -or $history.result[0].id -ne $expected -or
        $history.result[0].contestId -ne 2291 -or $history.result[0].problem.index -cne 'A' -or
        $history.result[0].author.members[0].handle -cne $target.account) {
        throw 'Latest submission or account changed. Stopped.'
    }
}
function CheckForm($page) {
    $boxes = $page.FindAll($desc, (Kind ComboBox))
    if ($boxes.Count -ne 2 -or (ValueOf $boxes[0]) -cne $problem -or (ValueOf $boxes[1]) -cne $language) {
        throw "Select $problem and $language in the submission form."
    }
    $emptyFile = $false
    foreach ($button in $page.FindAll($desc, (Kind Button))) {
        $pattern = $null
        if ($button.TryGetCurrentPattern([ValuePattern]::Pattern, [ref]$pattern) -and
            $pattern.Current.Value -match '^(No file chosen|\u672a\u9009\u62e9\u6587\u4ef6)$') {
            $emptyFile = $true
        }
    }
    if (!$emptyFile) { throw 'Expected an empty file selector.' }
    $send = ById $page 'singlePageSubmitButton'
    if (!$send -or !$send.Current.IsEnabled -or $send.Current.ControlType -ne [ControlType]::Button) {
        throw 'Submit button unavailable. Check the page for rate or verification messages.'
    }
    return $send
}
function Record($event, $id) {
    [ordered]@{utc=[DateTime]::UtcNow.ToString('o'); event=$event; source=$file.Name;
               sha256=$hash; previous=$previous; observed=$id} |
        ConvertTo-Json -Compress | Add-Content -LiteralPath "$state\submit.jsonl" -Encoding UTF8
}

$file = Get-Item -LiteralPath $Source
if ($file.DirectoryName -ne $PSScriptRoot -or $file.Name -notmatch '^CF2291A-(?:[a-zA-Z0-9]+-){3}V\d+(?:\.\d+)*(?:-[a-zA-Z0-9]+)?\.cpp$') {
    throw 'Expected a versioned CF2291A C++ file directly under research.'
}
if ($file.Name -match '^CF2291A-(?:[a-zA-Z0-9]+-){3}V(19|20)(\.1)?\.cpp$') {
    throw 'Archived experiment: remainder grouping is unsafe. See CF2291A_REVIEW.md section 27.1.'
}
$hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash
$code = Normalize ([IO.File]::ReadAllText($file.FullName, [Text.UTF8Encoding]::new($false, $true)))
if ([string]::IsNullOrWhiteSpace($code) -or $code.Contains([char]0)) { throw 'Invalid source.' }
if ($code.Length -gt 65535) { throw 'Codeforces: source editor limit is 65535 characters.' }
$window = [AutomationElement]::FromHandle([intptr]$target.window)
if (!$window -or $window.Current.ProcessId -ne $target.process -or
    (Get-Process -Id $target.process).ProcessName -ne 'msedge') {
    throw 'Dedicated Edge binding expired. Verify build/cf2291/submit-edge.json.'
}

$lock = [IO.File]::Open("$state\submit.lock", 'OpenOrCreate', 'ReadWrite', 'None')
try {
    if ($ResumeVerifiedAfter) {
        # After a human completes a challenge, preserve that exact submit page.
        # Never interact with the verification widget. Require its success
        # indicator both before filling and after the normal seven-second wait.
        if (!$Submit) { throw 'For an already verified page, an explicit send is required.' }
        $tabs = @($window.FindAll($desc, (Kind TabItem)) | Where-Object {
            $_.Current.Name.StartsWith('Submit Code - Codeforces')
        })
        if ($tabs.Count -ne 1) { throw 'Need one verified contest submission tab.' }
        $tabs[0].GetCurrentPattern([SelectionItemPattern]::Pattern).Select()
        $page = WaitPage "$base/submit"
        $text = $page.GetCurrentPattern([TextPattern]::Pattern).DocumentRange.GetText(-1)
        if ($text -notmatch '(?m)^(Success!|\u6210\u529f[\uff01!])\s*$') {
            throw 'Please finish manual verification first. No submission sent.'
        }
        $previous = $ResumeVerifiedAfter
        VerifyPrevious $previous
    } else {
        $tabs = @($window.FindAll($desc, (Kind TabItem)) | Where-Object {
            $_.Current.Name.StartsWith("Status - $title - Codeforces")
        })
        if ($tabs.Count -ne 1) { throw "Keep one $base/my tab in the dedicated window." }
        $tabs[0].GetCurrentPattern([SelectionItemPattern]::Pattern).Select()
        $my = WaitPage "$base/my"
        $previous = LatestId $my
        Follow $my "$base/submit"
        $page = WaitPage "$base/submit"
    }
    $null = CheckForm $page
    $toggle = (WaitEditorControl $page 'toggleEditorCheckbox').GetCurrentPattern([TogglePattern]::Pattern)
    $restore = $toggle.Current.ToggleState -eq [ToggleState]::Off
    $written = $false
    $sent = $false
    try {
        if ($restore) { SwitchEditor $page $toggle ([ToggleState]::On) }
        $field = WaitEditorControl $page 'sourceCodeTextarea'
        if (!(EditorMatches $field '')) { throw 'Source editor not empty.' }
        WriteEditor $field $code
        $written = $true
        if ($Submit) {
            Write-Output 'Waiting 7 seconds for Codeforces verification...'
            Start-Sleep -Seconds 7
        }
        $page = WaitPage "$base/submit"
        $send = CheckForm $page
        if (!(EditorMatches (ById $page 'sourceCodeTextarea') $code) -or
            (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash -ne $hash) {
            throw 'Editor readback or local file changed. Stopped.'
        }
        Write-Output "Verified CF2291A / $language / $($file.Name) / $($code.Length) characters / SHA256 $hash"
        if ($Submit) {
            $formText = $page.GetCurrentPattern([TextPattern]::Pattern).DocumentRange.GetText(-1)
            if ($formText -notmatch '(?m)^(Success!|\u6210\u529f[\uff01!])\s*$') {
                throw 'Verification not confirmed after 7 seconds. No submission sent.'
            }
            Record 'dispatch' $null
            $sent = $true
            InvokeControl $send
        }
    } finally {
        if (!$sent -and (ValueOf (GetPage)) -ceq "$base/submit") {
            if ($written -and (EditorMatches $field $code)) {
                WriteEditor $field ''
            }
            if ($restore -and $toggle.Current.ToggleState -eq [ToggleState]::On) {
                SwitchEditor $page $toggle ([ToggleState]::Off)
            }
        }
    }
    if (!$sent) { Follow $page "$base/my" }
    $current = LatestId (WaitPage "$base/my" 20)
    if (!$sent) {
        if ($current -ne $previous) { throw 'Submission list changed during preview.' }
        Write-Output "Dry run OK. No submission. Latest ID: $current"
    } else {
        if ($current -le $previous) { throw 'No new ID confirmed. Inspect My Submissions before retrying.' }
        Record 'observed' $current
        Write-Output "New entry on My Submissions: $base/submission/$current"
    }
} finally {
    $lock.Dispose()
}
