
#!/usr/bin/env fish

set -g APP_STATUS "정상 작동"

set -g usernames admin user visitor
set -g passwords admin123 user123 visitor123
set -g roles 관리자 사용자 방문자
set -g user_ids 1001 1002 1003

set -g session_active false
set -g session_user ""
set -g session_role ""
set -g session_id ""

set -g login_attempts 0
set -g max_attempts 3
set -g account_locked false

set -g audit_events

function timestamp
    date "+%Y-%m-%d %H:%M:%S"
end

function audit
    set -l entry "["(timestamp)"] $argv[1]"
    set -ga audit_events "$entry"
end

function pause
    read -P "계속하려면 ENTER 키를 누르세요..."
end

function header
    clear
    echo "========================================"
    echo "          $APP_NAME v$APP_VERSION"
    echo "========================================"
    echo "시스템 상태 : $APP_STATUS"
    echo "현재 시간   : "(timestamp)
    echo "========================================"
end

function find_user
    contains -i -- $argv[1] $usernames
end

function generate_session_id
    string join "" (random) "-" (random) "-" (random)
end

function login
    set -l username $argv[1]
    set -l password $argv[2]

    if test "$account_locked" = true
        echo "로그인이 일시적으로 차단되었습니다."
        return 1
    end

    set -l index (find_user "$username")

    if test -z "$index"
        set -g login_attempts (math $login_attempts + 1)
        audit "로그인 실패: 존재하지 않는 계정"
        echo "사용자를 찾을 수 없습니다."
        return 1
    end

    if test "$password" != "$passwords[$index]"
        set -g login_attempts (math $login_attempts + 1)
        audit "로그인 실패: $username"

        if test $login_attempts -ge $max_attempts
            set -g account_locked true
            echo "로그인 시도 횟수를 초과했습니다."
            echo "계정 인증이 차단되었습니다."
        else
            echo "비밀번호가 올바르지 않습니다."
            echo "남은 시도 횟수: "(math $max_attempts - $login_attempts)
        end

        return 1
    end

    set -g login_attempts 0
    set -g session_active true
    set -g session_user $username
    set -g session_role $roles[$index]
    set -g session_id (generate_session_id)

    audit "로그인 성공: $username"

    echo "인증이 완료되었습니다."
    echo "환영합니다, $username 님."
    echo "계정 권한: $session_role"

    return 0
end

function logout
    if test "$session_active" != true
        echo "활성화된 세션이 없습니다."
        return 1
    end

    audit "세션 종료: $session_user"

    set -g session_active false
    set -g session_user ""
    set -g session_role ""
    set -g session_id ""

    echo "세션이 정상적으로 종료되었습니다."
end

function require_auth
    if test "$session_active" != true
        echo "접근이 거부되었습니다."
        echo "먼저 로그인해 주세요."
        return 1
    end

    return 0
end

function require_role
    set -l required $argv[1]

    require_auth
    or return 1

    if test "$session_role" != "$required"
        echo "접근 권한이 없습니다."
        echo "필요한 권한: $required"
        return 1
    end

    return 0
end

function show_session
    require_auth
    or return 1

    echo ""
    echo "세션 정보"
    echo "사용자 이름 : $session_user"
    echo "계정 권한   : $session_role"
    echo "세션 ID     : $session_id"
    echo "세션 상태   : 활성화"
end

function change_password
    require_auth
    or return 1

    set -l index (find_user "$session_user")
    set -l old_password $argv[1]
    set -l new_password $argv[2]

    if test "$old_password" != "$passwords[$index]"
        echo "현재 비밀번호가 올바르지 않습니다."
        audit "비밀번호 변경 실패: $session_user"
        return 1
    end

    if test (string length "$new_password") -lt 8
        echo "비밀번호는 최소 8자 이상이어야 합니다."
        return 1
    end

    set -g passwords[$index] "$new_password"

    audit "비밀번호 변경: $session_user"
    echo "비밀번호가 변경되었습니다."
end

function create_user
    require_role 관리자
    or return 1

    set -l username $argv[1]
    set -l password $argv[2]
    set -l role $argv[3]

    if test -z "$username" -o -z "$password"
        echo "필수 정보가 누락되었습니다."
        return 1
    end

    if contains -- $username $usernames
        echo "이미 존재하는 사용자 이름입니다."
        return 1
    end

    if not contains -- $role 관리자 사용자 방문자
        echo "유효하지 않은 권한입니다."
        return 1
    end

    if test (string length "$password") -lt 8
        echo "비밀번호는 최소 8자 이상이어야 합니다."
        return 1
    end

    set -ga usernames "$username"
    set -ga passwords "$password"
    set -ga roles "$role"

    set -l next_id (math $user_ids[-1] + 1)
    set -ga user_ids $next_id

    audit "계정 생성: $username"

    echo "새 계정이 생성되었습니다."
    echo "사용자 ID: $next_id"
end

function list_users
    require_role 관리자
    or return 1

    echo ""
    echo "등록된 사용자 목록"

    for i in (seq (count $usernames))
        printf "%-8s %-16s %-12s\n" "$user_ids[$i]" "$usernames[$i]" "$roles[$i]"
    end
end

function show_audit
    require_role 관리자
    or return 1

    echo ""
    echo "시스템 활동 기록"

    if test (count $audit_events) -eq 0
        echo "기록된 활동이 없습니다."
    else
        for event in $audit_events
            echo "$event"
        end
    end
end

function loading
    set -l frames "시스템 초기화 중" "시스템 초기화 중." "시스템 초기화 중.." "시스템 초기화 중..."

    for i in (seq 1 8)
        printf "\r%-30s" "$frames[(math (math $i - 1) % 4 + 1)]"
        sleep 0.15
    end

    printf "\r%-30s\n" "초기화가 완료되었습니다."
end

function dashboard
    while true
        header

        echo "로그인 계정: $session_user"
        echo "사용자 권한: $session_role"
        echo ""
        echo "1. 세션 정보"
        echo "2. 비밀번호 변경"
        echo "3. 사용자 목록"
        echo "4. 새 계정 생성"
        echo "5. 시스템 활동 기록"
        echo "6. 로그아웃"
        echo "0. 프로그램 종료"
        echo ""

        read -P "nexus> " choice

        switch "$choice"
            case 1
                show_session
                pause
            case 2
                read -s -P "현재 비밀번호: " old_password
                echo
                read -s -P "새 비밀번호: " new_password
                echo
                change_password "$old_password" "$new_password"
                pause
            case 3
                list_users
                pause
            case 4
                read -P "사용자 이름: " new_username
                read -s -P "비밀번호: " new_user_password
                echo
                read -P "권한 (관리자/사용자/방문자): " new_role
                create_user "$new_username" "$new_user_password" "$new_role"
                pause
            case 5
                show_audit
                pause
            case 6
                logout
                return
            case 0
                logout
                exit
            case '*'
                echo "잘못된 메뉴 선택입니다."
                sleep 1
        end
    end
end

function main
    while true
        header

        echo "1. 로그인"
        echo "0. 종료"
        echo ""

        read -P "nexus> " choice

        switch "$choice"
            case 1
                read -P "사용자 이름: " username
                read -s -P "비밀번호: " password
                echo

                if login "$username" "$password"
                    loading
                    dashboard
                end

                pause
            case 0
                echo "$APP_NAME 시스템을 종료합니다."
                exit
            case '*'
                echo "잘못된 메뉴 선택입니다."
                sleep 1
        end
    end
end

main
