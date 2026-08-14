// 初始化数据
var players = [];

// 获取表格和表单元素
var scoreTable = document.getElementById("scoreTable");
var scoreForm = document.getElementById("scoreForm");

// 提交表单处理函数
scoreForm.addEventListener("submit", function(e) {
  e.preventDefault();

  // 获取输入值
  var name = document.getElementById("name").value;
  var yellowCards = parseInt(document.getElementById("yellowCards").value);
  var redCards = parseInt(document.getElementById("redCards").value);
  // 判断是否需要取模
  if (yellowCards >= 3) {
    redCards += Math.floor(yellowCards / 3);
    yellowCards %= 3;
  }

  // 查找是否已存在该选手
  var existingPlayer = players.find(function(player) {
    return player.name === name;
  });

  if (existingPlayer) {
    // 更新黄牌数和红牌数
    existingPlayer.yellowCards += yellowCards;
    existingPlayer.redCards += redCards;
    // 判断是否需要取模
    if (existingPlayer.yellowCards >= 3) {
      existingPlayer.redCards += Math.floor(existingPlayer.yellowCards / 3);
      existingPlayer.yellowCards %= 3;
    }
  } else {
    // 添加新选手
    players.push({
      name: name,
      yellowCards: yellowCards,
      redCards: redCards
    });
     
  }

  // 更新排名
  updateRankings();

  // 重置表单
  scoreForm.reset();
});

// 更新排名函数
function updateRankings() {
  // 根据黄牌数+红牌数*3排序
  players.sort(function(a, b) {
    var scoreA = a.yellowCards + a.redCards * 3;
    var scoreB = b.yellowCards + b.redCards * 3;
    return scoreB - scoreA;
  });

  // 清空表格内容
  while (scoreTable.rows.length > 1) {
    scoreTable.deleteRow(1);
  }

  // 重新填充表格
  players.forEach(function(player, index) {
    var row = scoreTable.insertRow(index + 1);
    row.insertCell(0).textContent = index + 1;
    row.insertCell(1).textContent = player.name;
    row.insertCell(2).textContent = player.yellowCards;
    row.insertCell(3).textContent = player.redCards;

    // 判断是否需要取模
    if (player.yellowCards >= 3) {
        player.redCards += Math.floor(player.yellowCards / 3);
        player.yellowCards %= 3;
    }
  });
}
