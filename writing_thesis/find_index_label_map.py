import re

def extract_labels_with_offset(latex_string: str, headstart: int = 0):
    """
    Extracts all \\label{...} entries from a LaTeX string
    and returns a dictionary:
    
        number (index + headstart) -> label_name
    """
    
    # Regex to match \label{...}
    pattern = r'\\label\{([^}]*)\}'
    
    labels = re.findall(pattern, latex_string)
    
    label_dict = {}
    
    for i, label in enumerate(labels, start=1):
        label_number = i + headstart
        label_dict[label_number] = label
    
    return label_dict


# ---------------- Example Usage ----------------

latex_code = r"""
% ================== max_size_all_files / max_dist_vs_max_size_incremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files:max_dist_vs_max_size_incremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files/max_dist_vs_max_size_incremental_setting.png}
    \caption{Maximum distance vs maximum graph size (incremental setting) for all files.}
    \label{fig:max_size_all_files:max_dist_vs_max_size_incremental_setting}
\end{figure}

% ================== max_size_all_files / max_dist_vs_max_size_decremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files:max_dist_vs_max_size_decremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files/max_dist_vs_max_size_decremental_setting.png}
    \caption{Maximum distance vs maximum graph size (decremental setting) for all files.}
    \label{fig:max_size_all_files:max_dist_vs_max_size_decremental_setting}
\end{figure}


% ================== max_size_all_files_K500 / max_dist_vs_max_size_incremental_setting_K_500.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files_K500:max_dist_vs_max_size_incremental_setting_K_500} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files_K500/max_dist_vs_max_size_incremental_setting_K_500.png}
    \caption{Maximum distance vs maximum graph size (incremental setting, $k=500$) for all files.}
    \label{fig:max_size_all_files_K500:max_dist_vs_max_size_incremental_setting_K_500}
\end{figure}

% ================== max_size_all_files_K500 / max_dist_vs_max_size_decremental_setting_K_500.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files_K500:max_dist_vs_max_size_decremental_setting_K_500} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files_K500/max_dist_vs_max_size_decremental_setting_K_500.png}
    \caption{Maximum distance vs maximum graph size (decremental setting, $k=500$) for all files.}
    \label{fig:max_size_all_files_K500:max_dist_vs_max_size_decremental_setting_K_500}
\end{figure}

% ================== max_size_big_files / max_dist_vs_max_size_incremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_big_files:max_dist_vs_max_size_incremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_big_files/max_dist_vs_max_size_incremental_setting.png}
    \caption{Maximum distance vs maximum graph size (incremental setting), including large graphs for faster algorithms.}
    \label{fig:max_size_big_files:max_dist_vs_max_size_incremental_setting}
\end{figure}

% ================== max_size_big_files / max_dist_vs_max_size_decremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_big_files:max_dist_vs_max_size_decremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_big_files/max_dist_vs_max_size_decremental_setting.png}
    \caption{Maximum distance vs maximum graph size (decremental setting), including large graphs for faster algorithms.}
    \label{fig:max_size_big_files:max_dist_vs_max_size_decremental_setting}
\end{figure}

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%TIME PLOTS%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% ================== max_size_all_files / time_ms_vs_max_size_incremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files:time_ms_vs_max_size_incremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files/time_ms_vs_max_size_incremental_setting.png}
    \caption{Runtime (ms) vs maximum graph size (incremental setting) for all files.}
    \label{fig:max_size_all_files:time_ms_vs_max_size_incremental_setting}
\end{figure}

% ================== max_size_all_files / time_ms_vs_max_size_decremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files:time_ms_vs_max_size_decremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files/time_ms_vs_max_size_decremental_setting.png}
    \caption{Runtime (ms) vs maximum graph size (decremental setting) for all files.}
    \label{fig:max_size_all_files:time_ms_vs_max_size_decremental_setting}
\end{figure}



% ================== max_size_all_files_K500 / time_ms_vs_max_size_incremental_setting_K_500.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files_K500:time_ms_vs_max_size_incremental_setting_K_500} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files_K500/time_ms_vs_max_size_incremental_setting_K_500.png}
    \caption{Runtime (ms) vs maximum graph size (incremental setting, $k=500$) for all files.}
    \label{fig:max_size_all_files_K500:time_ms_vs_max_size_incremental_setting_K_500}
\end{figure}

% ================== max_size_all_files_K500 / time_ms_vs_max_size_decremental_setting_K_500.png ==================
% TODO: Write about Figure~\ref{fig:max_size_all_files_K500:time_ms_vs_max_size_decremental_setting_K_500} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_all_files_K500/time_ms_vs_max_size_decremental_setting_K_500.png}
    \caption{Runtime (ms) vs maximum graph size (decremental setting, $k=500$) for all files.}
    \label{fig:max_size_all_files_K500:time_ms_vs_max_size_decremental_setting_K_500}
\end{figure}

% ================== max_size_big_files / time_ms_vs_max_size_incremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_big_files:time_ms_vs_max_size_incremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_big_files/time_ms_vs_max_size_incremental_setting.png}
    \caption{Runtime (ms) vs maximum graph size (incremental setting), including large graphs for faster algorithms.}
    \label{fig:max_size_big_files:time_ms_vs_max_size_incremental_setting}
\end{figure}

% ================== max_size_big_files / time_ms_vs_max_size_decremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:max_size_big_files:time_ms_vs_max_size_decremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/max_size_big_files/time_ms_vs_max_size_decremental_setting.png}
    \caption{Runtime (ms) vs maximum graph size (decremental setting), including large graphs for faster algorithms.}
    \label{fig:max_size_big_files:time_ms_vs_max_size_decremental_setting}
\end{figure}


% ================== all_size_all_files / time_ms_vs_size_incremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:all_size_all_files:time_ms_vs_size_incremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/all_size_all_files/time_ms_vs_size_incremental_setting.png}
    \caption{Runtime (ms) vs graph size (incremental setting).}
    \label{fig:all_size_all_files:time_ms_vs_size_incremental_setting}
\end{figure}

% ================== all_size_all_files / time_ms_vs_size_decremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:all_size_all_files:time_ms_vs_size_decremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/all_size_all_files/time_ms_vs_size_decremental_setting.png}
    \caption{Runtime (ms) vs graph size (decremental setting).}
    \label{fig:all_size_all_files:time_ms_vs_size_decremental_setting}
\end{figure}


% ================== all_size_big_files / time_ms_vs_size_incremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:all_size_big_files:time_ms_vs_size_incremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/all_size_big_files/time_ms_vs_size_incremental_setting.png}
    \caption{Runtime (ms) vs graph size (incremental setting), including larger graphs for faster algorithms.}
    \label{fig:all_size_big_files:time_ms_vs_size_incremental_setting}
\end{figure}

% ================== all_size_big_files / time_ms_vs_size_decremental_setting.png ==================
% TODO: Write about Figure~\ref{fig:all_size_big_files:time_ms_vs_size_decremental_setting} here.
% (Explain what this specific plot shows and the key takeaway.)
\begin{figure}[htbp]
    \centering
    \includegraphics[width=0.9\textwidth]{plots/all_size_big_files/time_ms_vs_size_decremental_setting.png}
    \caption{Runtime (ms) vs graph size (decremental setting), including larger graphs for faster algorithms.}
    \label{fig:all_size_big_files:time_ms_vs_size_decremental_setting}
\end{figure}
"""

headstart = 3

result = extract_labels_with_offset(latex_code, headstart)

print(result)

index_to_label_dict = {
    4: 'fig:max_size_all_files:max_dist_vs_max_size_incremental_setting', 
    5: 'fig:max_size_all_files:max_dist_vs_max_size_decremental_setting', 
    6: 'fig:max_size_all_files_K500:max_dist_vs_max_size_incremental_setting_K_500', 
    7: 'fig:max_size_all_files_K500:max_dist_vs_max_size_decremental_setting_K_500', 
    8: 'fig:max_size_big_files:max_dist_vs_max_size_incremental_setting', 
    9: 'fig:max_size_big_files:max_dist_vs_max_size_decremental_setting', 
    10: 'fig:max_size_all_files:time_ms_vs_max_size_incremental_setting', 
    11: 'fig:max_size_all_files:time_ms_vs_max_size_decremental_setting', 
    12: 'fig:max_size_all_files_K500:time_ms_vs_max_size_incremental_setting_K_500', 
    13: 'fig:max_size_all_files_K500:time_ms_vs_max_size_decremental_setting_K_500', 
    14: 'fig:max_size_big_files:time_ms_vs_max_size_incremental_setting', 
    15: 'fig:max_size_big_files:time_ms_vs_max_size_decremental_setting', 
    16: 'fig:all_size_all_files:time_ms_vs_size_incremental_setting', 
    17: 'fig:all_size_all_files:time_ms_vs_size_decremental_setting', 
    18: 'fig:all_size_big_files:time_ms_vs_size_incremental_setting', 
    19: 'fig:all_size_big_files:time_ms_vs_size_decremental_setting'
}