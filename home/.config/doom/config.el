;;; config.el -*- lexical-binding: t; -*-

(setq doom-theme nil
      doom-font (font-spec :family "undefined medium" :size 12)
      display-line-numbers-type 'relative
      org-directory (expand-file-name "~/org/")
      fancy-splash-image nil)

(custom-set-faces!
 '(default :background "#000000" :foreground "#dce5de" :height 120)
 '(cursor :background "#9fc08c")
 '(region :background "#30443a" :foreground "#dce5de")
 '(hl-line :background "#000000")
 '(mode-line :background "#9fc08c" :foreground "#000000" :weight bold)
 '(mode-line-inactive :background "#000000" :foreground "#82978a")
 '(header-line :background "#000000" :foreground "#dce5de")
 '(font-lock-comment-face :foreground "#82978a" :slant italic)
 '(font-lock-doc-face :foreground "#8eaaa0" :slant italic)
 '(font-lock-keyword-face :foreground "#d9603f" :weight bold)
 '(font-lock-string-face :foreground "#9fc08c")
 '(font-lock-function-name-face :foreground "#5fc9b0")
 '(font-lock-variable-name-face :foreground "#dce5de")
 '(font-lock-type-face :foreground "#d7b45a")
 '(font-lock-constant-face :foreground "#8eaaa0")
 '(font-lock-builtin-face :foreground "#9fc08c")
 '(font-lock-warning-face :foreground "#d9603f" :weight bold)
 '(+dashboard-banner :foreground "#9fc08c" :slant normal)
 '(+dashboard-menu-title :foreground "#5fc9b0")
 '(+dashboard-menu-desc :foreground "#dce5de")
 '(line-number :foreground "#5c7068" :background "#000000")
 '(line-number-current-line :foreground "#d7b45a" :background "#000000")
 '(isearch :background "#d7b45a" :foreground "#000000" :weight bold)
 '(lazy-highlight :background "#30443a" :foreground "#dce5de")
 '(match :background "#5fc9b0" :foreground "#000000"))

(defun my-gnu-dashboard-ascii ()
  (propertize
   (string-join
    '("  ,           ,"
      " /             \\"
      "((__-^^-,-^^-__))"
      " `-_---' `---_-'"
      "  `--|o` 'o|--'"
      "     \\  `  /"
      "      ): :("
      "      :o_o:"
      "       \"-\"")
    "\n")
   'face '+dashboard-banner))

(setq +dashboard-ascii-banner-fn #'my-gnu-dashboard-ascii)

(use-package! elfeed
  :defer t
  :init
  (setq elfeed-feeds
        '(("https://planet.emacslife.com/atom.xml" emacs)
          ("https://feeds.bbci.co.uk/news/world/rss.xml" world)
          ("https://hnrss.org/frontpage" technology)))
  (setq elfeed-db-directory
        (expand-file-name "elfeed" doom-local-dir)))

(after! mu4e
  (setq mu4e-maildir (expand-file-name "~/.mail")
        mu4e-get-mail-command "mbsync -a"
        mu4e-update-interval 300
        mu4e-sent-folder "/Proton/Sent"
        mu4e-drafts-folder "/Proton/Drafts"
        mu4e-trash-folder "/Proton/Trash"
        mu4e-refile-folder "/Proton/Archive"
        mu4e-maildir-shortcuts
        '(("/Proton/INBOX" . ?i)
          ("/Proton/Sent" . ?s)
          ("/Proton/Drafts" . ?d)
          ("/Proton/Archive" . ?a)
          ("/Proton/Trash" . ?t))
        user-mail-address "user@example.com"
        user-full-name "user"
        sendmail-program (or (executable-find "msmtp") "msmtp")
        message-send-mail-function #'message-send-mail-with-sendmail
        message-sendmail-f-is-evil t
        message-sendmail-extra-arguments '("--read-envelope-from")))

(map! :leader
      :desc "RSS Reader"
      "o r" #'elfeed
      :desc "Proton Mail"
      "o m" #'mu4e)
