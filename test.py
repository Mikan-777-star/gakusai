import os

# --- 設定 ---
FILE_NAME = 'random_file_2gb.bin'
FILE_SIZE_GB = 20
# ---------------

# 1GB = 1024 * 1024 * 1024 バイト
FILE_SIZE_BYTES = FILE_SIZE_GB * (1024**3)

# 一度に書き込むチャンクサイズ (例: 1MB)
# メモリ使用量を抑えるため
CHUNK_SIZE = 1 * (1024**2) # 1MB

print(f"'{FILE_NAME}' ({FILE_SIZE_GB}GB) の生成を開始します...")
print(f"合計サイズ: {FILE_SIZE_BYTES} バイト")

try:
    with open(FILE_NAME, 'wb') as f:
        bytes_written = 0
        while bytes_written < FILE_SIZE_BYTES:
            # 残りの書き込むサイズを計算 (ファイルの最後に達した場合)
            remaining_bytes = FILE_SIZE_BYTES - bytes_written
            size_to_write = min(CHUNK_SIZE, remaining_bytes)
            
            # OSの機能を使って効率的にランダムなバイトを生成
            random_data = os.urandom(size_to_write)
            
            f.write(random_data)
            bytes_written += size_to_write

            # 進捗表示 (オプション)
            progress = (bytes_written / FILE_SIZE_BYTES) * 100
            # 標準出力をフラッシュして、進捗が一行で更新されるようにする
            print(f"\r進捗: {progress:.2f}% ({bytes_written / (1024**3):.2f}GB / {FILE_SIZE_GB}GB)", end="", flush=True)

    print(f"\n'{FILE_NAME}' の生成が完了しました。")

except IOError as e:
    print(f"\nエラー: ファイルの書き込みに失敗しました。 {e}")
except Exception as e:
    print(f"\n予期せぬエラーが発生しました: {e}")